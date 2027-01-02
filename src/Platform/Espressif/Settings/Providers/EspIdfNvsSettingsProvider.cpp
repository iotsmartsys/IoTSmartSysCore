// Platform/Espressif/Settings/EspIdfNvsSettingsProvider.cpp
#include "EspIdfNvsSettingsProvider.h"

#ifdef ESP32
#include "Config/BuildConfig.h"
#include "Config/WifiCredentials.h"
#include "Contracts/Common/StateResult.h"
#include "Contracts/Providers/ServiceProvider.h"
#include "Platform/Espressif/Providers/DeviceIdentityProvider.h"

#include <cstdio>
#include "esp_system.h"
#include "esp_mac.h"
#include <cstring>
#include <algorithm>
#include <memory>
#include <new>
#include <type_traits>

namespace iotsmartsys::platform::espressif
{
    namespace
    {
        struct LegacyMqttConfig
        {
            char host[128];
            std::int32_t port;
            char user[64];
            char password[64];
            char protocol[8];
            std::int32_t ttl;
        };

        template <std::size_t Profiles>
        struct LegacyMqttSettings
        {
            LegacyMqttConfig brokers[Profiles];
            char announce_topic[128];
            char command_topic[128];
            char notify_topic[128];
            char profile[16];
        };

        struct LegacyFirmware
        {
            char url[128];
            char manifest[160];
            std::uint8_t verify_sha256;
            char update[8];
        };

        struct LegacyWifi
        {
            char ssid[64];
            char password[64];
        };

        struct LegacyProfileWifi
        {
            char primary_ssid[64];
            char primary_password[64];
            char secondary_ssid[64];
            char secondary_password[64];
            char tertiary_ssid[64];
            char tertiary_password[64];
            char profile[16];
            char ssid[64];
            char password[64];
        };

        struct LegacyApi
        {
            char url[128];
            char key[128];
            char basic_auth[160];
        };

        // v3 and v4 share a layout. Their version numbers distinguish the read defaults.
        struct LegacySettingsV3V4
        {
            std::uint32_t version;
            std::uint8_t in_config_mode;
            std::int32_t logLevel;
            LegacyMqttSettings<2> mqtt;
            LegacyFirmware firmware;
            LegacyWifi wifi;
            LegacyApi api;
        };

        template <typename Wifi>
        struct LegacySettings
        {
            std::uint32_t version;
            std::uint8_t in_config_mode;
            std::uint8_t device_registered;
            std::int32_t logLevel;
            LegacyMqttSettings<3> mqtt;
            LegacyFirmware firmware;
            Wifi wifi;
            LegacyApi api;
        };

        using LegacySettingsV5 = LegacySettings<LegacyWifi>;
        using LegacySettingsV6 = LegacySettings<LegacyProfileWifi>;

        struct LegacySettingsV7
        {
            std::uint32_t version;
            std::uint8_t in_config_mode;
            std::uint8_t device_registered;
            std::int32_t logLevel;
            std::int32_t collect_interval_metrics;
            LegacyMqttSettings<3> mqtt;
            LegacyFirmware firmware;
            LegacyProfileWifi wifi;
            LegacyApi api;
        };

        static_assert(sizeof(LegacySettingsV3V4) == 1800);
        static_assert(sizeof(LegacySettingsV5) == 2072);
        static_assert(sizeof(LegacySettingsV6) == 2472);
        static_assert(sizeof(LegacySettingsV7) == 2476);

        template <typename Legacy, typename Stored>
        void importLegacy(const Legacy &src, Stored &dst)
        {
            dst.version = src.version;
            dst.in_config_mode = src.in_config_mode;
            dst.logLevel = src.logLevel;
            if constexpr (!std::is_same<Legacy, LegacySettingsV3V4>::value)
            {
                dst.device_registered = src.device_registered;
            }
            if constexpr (std::is_same<Legacy, LegacySettingsV7>::value)
            {
                dst.collect_interval_metrics = src.collect_interval_metrics;
            }

            const auto copyBroker = [](const LegacyMqttConfig &legacy, auto &broker)
            {
                std::memcpy(broker.host, legacy.host, sizeof(legacy.host));
                broker.port = legacy.port;
                std::memcpy(broker.user, legacy.user, sizeof(legacy.user));
                std::memcpy(broker.password, legacy.password, sizeof(legacy.password));
                std::memcpy(broker.protocol, legacy.protocol, sizeof(legacy.protocol));
                broker.ttl = legacy.ttl;
            };
            copyBroker(src.mqtt.brokers[0], dst.mqtt.primary);
            copyBroker(src.mqtt.brokers[1], dst.mqtt.secondary);
            if constexpr (!std::is_same<Legacy, LegacySettingsV3V4>::value)
            {
                copyBroker(src.mqtt.brokers[2], dst.mqtt.tertiary);
            }
            else
            {
                dst.mqtt.tertiary.port = core::settings::MqttConfig{}.port;
            }
            std::memcpy(dst.mqtt.announce_topic, src.mqtt.announce_topic, sizeof(src.mqtt.announce_topic));
            std::memcpy(dst.mqtt.command_topic, src.mqtt.command_topic, sizeof(src.mqtt.command_topic));
            std::memcpy(dst.mqtt.notify_topic, src.mqtt.notify_topic, sizeof(src.mqtt.notify_topic));
            std::memcpy(dst.mqtt.profile, src.mqtt.profile, sizeof(src.mqtt.profile));

            // Preserve stored values before runtime overrides or normalization.
            static_assert(sizeof(dst.firmware) == sizeof(src.firmware));
            static_assert(sizeof(dst.api) == sizeof(src.api));
            std::memcpy(&dst.firmware, &src.firmware, sizeof(src.firmware));
            std::memcpy(&dst.api, &src.api, sizeof(src.api));

            if constexpr (std::is_same<decltype(src.wifi), LegacyProfileWifi>::value)
            {
                static_assert(sizeof(dst.wifi) == sizeof(src.wifi));
                std::memcpy(&dst.wifi, &src.wifi, sizeof(src.wifi));
            }
            else
            {
                std::memcpy(dst.wifi.ssid, src.wifi.ssid, sizeof(src.wifi.ssid));
                std::memcpy(dst.wifi.password, src.wifi.password, sizeof(src.wifi.password));
                std::memcpy(dst.wifi.profile, "primary", sizeof("primary"));
                if constexpr (std::is_same<Legacy, LegacySettingsV5>::value)
                {
                    std::memcpy(dst.wifi.primary_ssid, src.wifi.ssid, sizeof(src.wifi.ssid));
                    std::memcpy(dst.wifi.primary_password, src.wifi.password, sizeof(src.wifi.password));
                }
            }
        }

        const char *compiledEnvironmentId()
        {
#ifdef IOTSMARTSYS_ENV_ID
            return IOTSMARTSYS_ENV_ID;
#else
            return "";
#endif
        }

        std::string resolveFirmwareManifest(std::string manifest)
        {
            static constexpr const char *kEnvIdPlaceholder = "{env_id}";
            const char *envId = compiledEnvironmentId();
            if (!envId || envId[0] == '\0')
            {
                return manifest;
            }

            std::size_t pos = 0;
            while ((pos = manifest.find(kEnvIdPlaceholder, pos)) != std::string::npos)
            {
                manifest.replace(pos, std::strlen(kEnvIdPlaceholder), envId);
                pos += std::strlen(envId);
            }

            return manifest;
        }

        void applyCompiledWifiOverride(core::settings::Settings &settings)
        {
            if (settings.wifi.isValid())
            {
                settings.wifi.syncSelectedLegacyFields();
                return;
            }

            if (iotsmartsys::config::hasWifiCredentials())
            {
                settings.wifi.ssid = iotsmartsys::config::kWifiCredentials[0].ssid;
                settings.wifi.password = iotsmartsys::config::kWifiCredentials[0].password;
                settings.wifi.primary.ssid = settings.wifi.ssid;
                settings.wifi.primary.password = settings.wifi.password;
                settings.wifi.profile = "primary";
                settings.in_config_mode = false;
                return;
            }

#if defined(WIFI_SSID) && defined(WIFI_PASSWORD)
            settings.wifi.ssid = WIFI_SSID;
            settings.wifi.password = WIFI_PASSWORD;
            settings.wifi.primary.ssid = settings.wifi.ssid;
            settings.wifi.primary.password = settings.wifi.password;
            settings.wifi.profile = "primary";
            settings.in_config_mode = false;
#endif
        }
    } // namespace

    // Storage estável para Settings::clientId (const char*) sem heap.
    // Se você tiver vários devices/tasks chamando load(), isso ainda é ok se for só “um clientId por firmware”.
    static char s_clientId[32] = {0};

    static void ensureClientId(iotsmartsys::core::settings::Settings &dst)
    {
        iotsmartsys::platform::espressif::providers::DeviceIdentityProvider identityProvider;
        const std::string deviceId = identityProvider.getDeviceID();
        const std::size_t n = std::min(sizeof(s_clientId) - 1, deviceId.size());
        std::memcpy(s_clientId, deviceId.data(), n);
        s_clientId[n] = '\0';

        dst.clientId = s_clientId;
    }

    using namespace iotsmartsys::core;
    using core::common::StateResult;

    static StateResult map_esp_err(esp_err_t e)
    {
        switch (e)
        {
        case ESP_OK:
            return StateResult::Ok;
#ifdef ESP_ERR_NVS_NOT_FOUND
        case ESP_ERR_NVS_NOT_FOUND:
            return StateResult::NotFound;
#endif
        case ESP_ERR_NO_MEM:
            return StateResult::NoMem;
        case ESP_ERR_INVALID_ARG:
            return StateResult::InvalidArg;
        case ESP_ERR_INVALID_STATE:
            return StateResult::InvalidState;
        case ESP_ERR_TIMEOUT:
            return StateResult::Timeout;
        default:
            return StateResult::StorageReadFail;
        }
    }

    EspIdfNvsSettingsProvider::EspIdfNvsSettingsProvider()
        : _logger(iotsmartsys::core::ServiceProvider::instance().logger())
    {
    }

    esp_err_t EspIdfNvsSettingsProvider::ensureNvsInit()
    {
        esp_err_t err = nvs_flash_init();
        if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
        {
            // NVS inválido/cheio/versão mudou
            ESP_ERROR_CHECK(nvs_flash_erase());
            err = nvs_flash_init();
        }
        return err;
    }

    void EspIdfNvsSettingsProvider::copyStr(char *dst, std::size_t dstSize, const std::string &src)
    {
        if (!dst || dstSize == 0)
            return;
        // copia truncando e garantindo '\0'
        const std::size_t n = std::min(dstSize - 1, src.size());
        std::memcpy(dst, src.data(), n);
        dst[n] = '\0';
    }

    void EspIdfNvsSettingsProvider::copyStrIfNotEmpty(char *dst, std::size_t dstSize, const std::string &src)
    {
        if (!src.empty())
            copyStr(dst, dstSize, src);
    }

    std::string EspIdfNvsSettingsProvider::toString(const char *src)
    {
        return (src && *src) ? std::string(src) : std::string();
    }

    void EspIdfNvsSettingsProvider::toStored(const core::settings::Settings &src, StoredSettings &dst)
    {
        dst.in_config_mode = src.in_config_mode ? 1 : 0;
        dst.logLevel = static_cast<int>(src.logLevel);
        dst.collect_interval_metrics = static_cast<std::int32_t>(src.collect_interval_metrics);

        auto applyMqttConfig = [&](const core::settings::MqttConfig &srcCfg, StoredMqttConfig &dstCfg)
        {
            if (!srcCfg.host.empty())
            {
                copyStr(dstCfg.host, sizeof(dstCfg.host), srcCfg.host);
                dstCfg.port = srcCfg.port;
                copyStrIfNotEmpty(dstCfg.user, sizeof(dstCfg.user), srcCfg.user);
                copyStrIfNotEmpty(dstCfg.password, sizeof(dstCfg.password), srcCfg.password);
                copyStrIfNotEmpty(dstCfg.protocol, sizeof(dstCfg.protocol), srcCfg.protocol);
                dstCfg.ttl = srcCfg.ttl;
            }
        };

        applyMqttConfig(src.mqtt.primary, dst.mqtt.primary);
        applyMqttConfig(src.mqtt.secondary, dst.mqtt.secondary);
        applyMqttConfig(src.mqtt.tertiary, dst.mqtt.tertiary);

        // topics
        copyStrIfNotEmpty(dst.mqtt.announce_topic, sizeof(dst.mqtt.announce_topic), src.mqtt.announce_topic);
        copyStrIfNotEmpty(dst.mqtt.command_topic, sizeof(dst.mqtt.command_topic), src.mqtt.command_topic);
        copyStrIfNotEmpty(dst.mqtt.notify_topic, sizeof(dst.mqtt.notify_topic), src.mqtt.notify_topic);
        copyStrIfNotEmpty(dst.mqtt.profile, sizeof(dst.mqtt.profile), src.mqtt.profile);

        // firmware
        if (src.firmware.isValid())
        {
            copyStr(dst.firmware.url, sizeof(dst.firmware.url), src.firmware.url);
            copyStr(dst.firmware.manifest, sizeof(dst.firmware.manifest), src.firmware.manifest);
            dst.firmware.verify_sha256 = src.firmware.verify_sha256 ? 1 : 0;
        }

        copyStr(dst.firmware.update, sizeof(dst.firmware.update), src.firmware.update);

        // wifi (only apply when we have at least one valid profile/legacy pair)
        core::settings::WifiConfig normalizedWifi = src.wifi;
        normalizedWifi.syncSelectedLegacyFields();
        if (normalizedWifi.isValid())
        {
            storeWifi(normalizedWifi, dst.wifi);
        }

        // api
        if (src.api.isValid())
        {
            copyStr(dst.api.url, sizeof(dst.api.url), src.api.url);
            copyStr(dst.api.key, sizeof(dst.api.key), src.api.key);
        }
    }

    void EspIdfNvsSettingsProvider::storeWifi(const core::settings::WifiConfig &wifi, StoredWifiConfig &out)
    {
        copyStr(out.primary_ssid, sizeof(out.primary_ssid), wifi.primary.ssid);
        copyStr(out.primary_password, sizeof(out.primary_password), wifi.primary.password);
        copyStr(out.secondary_ssid, sizeof(out.secondary_ssid), wifi.secondary.ssid);
        copyStr(out.secondary_password, sizeof(out.secondary_password), wifi.secondary.password);
        copyStr(out.tertiary_ssid, sizeof(out.tertiary_ssid), wifi.tertiary.ssid);
        copyStr(out.tertiary_password, sizeof(out.tertiary_password), wifi.tertiary.password);
        copyStr(out.profile, sizeof(out.profile), wifi.profile.empty() ? "primary" : wifi.profile);
        copyStr(out.ssid, sizeof(out.ssid), wifi.ssid);
        copyStr(out.password, sizeof(out.password), wifi.password);
    }

    void EspIdfNvsSettingsProvider::fromStored(const StoredSettings &src, core::settings::Settings &dst)
    {
        dst.in_config_mode = (src.in_config_mode != 0);
        dst.device_registered = false;
        if (src.collect_interval_metrics > 0)
        {
            dst.collect_interval_metrics = src.collect_interval_metrics;
        }

    // MQTT primary
        dst.mqtt.primary.host = toString(src.mqtt.primary.host);
        dst.mqtt.primary.port = static_cast<int>(src.mqtt.primary.port);
        dst.mqtt.primary.user = toString(src.mqtt.primary.user);
        dst.mqtt.primary.password = toString(src.mqtt.primary.password);
        dst.mqtt.primary.protocol = toString(src.mqtt.primary.protocol);
        dst.mqtt.primary.ttl = static_cast<int>(src.mqtt.primary.ttl);

        // MQTT secondary
        dst.mqtt.secondary.host = toString(src.mqtt.secondary.host);
        dst.mqtt.secondary.port = static_cast<int>(src.mqtt.secondary.port);
        dst.mqtt.secondary.user = toString(src.mqtt.secondary.user);
        dst.mqtt.secondary.password = toString(src.mqtt.secondary.password);
        dst.mqtt.secondary.protocol = toString(src.mqtt.secondary.protocol);
        dst.mqtt.secondary.ttl = static_cast<int>(src.mqtt.secondary.ttl);

    // MQTT tertiary
    dst.mqtt.tertiary.host = toString(src.mqtt.tertiary.host);
    dst.mqtt.tertiary.port = static_cast<int>(src.mqtt.tertiary.port);
    dst.mqtt.tertiary.user = toString(src.mqtt.tertiary.user);
    dst.mqtt.tertiary.password = toString(src.mqtt.tertiary.password);
    dst.mqtt.tertiary.protocol = toString(src.mqtt.tertiary.protocol);
    dst.mqtt.tertiary.ttl = static_cast<int>(src.mqtt.tertiary.ttl);

        // topics
        dst.mqtt.announce_topic = toString(src.mqtt.announce_topic);
        dst.mqtt.command_topic = toString(src.mqtt.command_topic);
        dst.mqtt.notify_topic = toString(src.mqtt.notify_topic);
        dst.mqtt.profile = toString(src.mqtt.profile);
        if (src.version != 3 && dst.mqtt.profile.empty())
        {
            dst.mqtt.profile = "primary";
        }

        // firmware
        dst.firmware.url = toString(src.firmware.url);
        dst.firmware.manifest = resolveFirmwareManifest(toString(src.firmware.manifest));
        dst.firmware.verify_sha256 = (src.firmware.verify_sha256 != 0);
        dst.firmware.update = toString(src.firmware.update);

        // wifi
        dst.wifi.primary.ssid = toString(src.wifi.primary_ssid);
        dst.wifi.primary.password = toString(src.wifi.primary_password);
        dst.wifi.secondary.ssid = toString(src.wifi.secondary_ssid);
        dst.wifi.secondary.password = toString(src.wifi.secondary_password);
        dst.wifi.tertiary.ssid = toString(src.wifi.tertiary_ssid);
        dst.wifi.tertiary.password = toString(src.wifi.tertiary_password);
        dst.wifi.profile = toString(src.wifi.profile);
        dst.wifi.ssid = toString(src.wifi.ssid);
        dst.wifi.password = toString(src.wifi.password);
        if (src.version >= 6)
        {
            dst.wifi.syncSelectedLegacyFields();
        }

// api
#ifdef IOTSMARTSYS_API_URL
        dst.api.url = IOTSMARTSYS_API_URL;
#else
        dst.api.url = toString(src.api.url);
#endif

        dst.api.key = toString(src.api.key);
        dst.api.basic_auth.clear();
        switch (src.logLevel)
        {
        case 0:
            dst.logLevel = iotsmartsys::core::LogLevel::Error;
            break;
        case 1:
            dst.logLevel = iotsmartsys::core::LogLevel::Warn;
            break;
        case 2:
            dst.logLevel = iotsmartsys::core::LogLevel::Info;
            break;
        case 3:
            dst.logLevel = iotsmartsys::core::LogLevel::Debug;
            break;
        case 4:
            dst.logLevel = iotsmartsys::core::LogLevel::Trace;
            break;
        default:
            dst.logLevel = iotsmartsys::core::LogLevel::Error;
            break;
        }
        ensureClientId(dst);
    }

    template <typename Legacy, typename Stored>
    static StateResult readLegacy(nvs_handle_t handle, const char *key, Stored &out,
                                  std::uint32_t firstVersion, std::uint32_t lastVersion)
    {
        std::unique_ptr<Legacy> legacy(new (std::nothrow) Legacy{});
        if (!legacy)
        {
            return StateResult::NoMem;
        }
        std::size_t size = sizeof(Legacy);
        const esp_err_t err = nvs_get_blob(handle, key, legacy.get(), &size);
        if (err != ESP_OK)
        {
            return map_esp_err(err);
        }
        if (size != sizeof(Legacy) || legacy->version < firstVersion || legacy->version > lastVersion)
        {
            return StateResult::StorageVersionMismatch;
        }
        importLegacy(*legacy, out);
        return StateResult::Ok;
    }

    StateResult EspIdfNvsSettingsProvider::readStored(nvs_handle_t handle, StoredSettings &out)
    {
        static_assert(sizeof(StoredMqttConfig) == 528);
        static_assert(sizeof(StoredSettings) == 3244);
        std::size_t size = 0;
        const esp_err_t err = nvs_get_blob(handle, NVS_KEY, nullptr, &size);
        if (err != ESP_OK)
        {
            return map_esp_err(err);
        }

        switch (size)
        {
        case sizeof(StoredSettings):
        {
            const esp_err_t readErr = nvs_get_blob(handle, NVS_KEY, &out, &size);
            if (readErr != ESP_OK)
            {
                return map_esp_err(readErr);
            }
            return (size == sizeof(out) && out.version == STORAGE_VERSION)
                ? StateResult::Ok : StateResult::StorageVersionMismatch;
        }
        case sizeof(LegacySettingsV7):
            return readLegacy<LegacySettingsV7>(handle, NVS_KEY, out, 7, 7);
        case sizeof(LegacySettingsV6):
            return readLegacy<LegacySettingsV6>(handle, NVS_KEY, out, 6, 6);
        case sizeof(LegacySettingsV5):
            return readLegacy<LegacySettingsV5>(handle, NVS_KEY, out, 5, 5);
        case sizeof(LegacySettingsV3V4):
            return readLegacy<LegacySettingsV3V4>(handle, NVS_KEY, out, 3, 4);
        default:
            return StateResult::StorageVersionMismatch;
        }
    }

    bool EspIdfNvsSettingsProvider::exists()
    {
        if (ensureNvsInit() != ESP_OK)
        {
            return false;
        }
        nvs_handle_t handle;
        if (nvs_open(NVS_NAMESPACE, NVS_READONLY, &handle) != ESP_OK)
        {
            return false;
        }
        std::size_t size = 0;
        const esp_err_t err = nvs_get_blob(handle, NVS_KEY, nullptr, &size);
        nvs_close(handle);
        return err == ESP_OK &&
               (size == sizeof(StoredSettings) || size == sizeof(LegacySettingsV7) ||
                size == sizeof(LegacySettingsV6) || size == sizeof(LegacySettingsV5) ||
                size == sizeof(LegacySettingsV3V4));
    }

    StateResult EspIdfNvsSettingsProvider::load(core::settings::Settings &out)
    {
        esp_err_t err = ensureNvsInit();
        if (err != ESP_OK)
        {
            return map_esp_err(err);
        }
        std::unique_ptr<StoredSettings> stored(new (std::nothrow) StoredSettings{});
        if (!stored)
        {
            return StateResult::NoMem;
        }
        nvs_handle_t handle;
        err = nvs_open(NVS_NAMESPACE, NVS_READONLY, &handle);
        if (err != ESP_OK)
        {
            return map_esp_err(err);
        }
        const StateResult result = readStored(handle, *stored);
        nvs_close(handle);
        if (result == StateResult::Ok)
        {
            fromStored(*stored, out);
            applyCompiledWifiOverride(out);
        }
        return result;
    }

    StateResult EspIdfNvsSettingsProvider::writeStored(nvs_handle_t handle, StoredSettings &settings)
    {
        settings.version = STORAGE_VERSION;
        std::memset(settings.api.basic_auth, 0, sizeof(settings.api.basic_auth));
        esp_err_t err = nvs_set_blob(handle, NVS_KEY, &settings, sizeof(settings));
        if (err == ESP_OK)
        {
            err = nvs_commit(handle);
        }
        return map_esp_err(err);
    }

    StateResult EspIdfNvsSettingsProvider::save(const core::settings::Settings &settings)
    {
        esp_err_t err = ensureNvsInit();
        if (err != ESP_OK)
        {
            return map_esp_err(err);
        }
        std::unique_ptr<StoredSettings> stored(new (std::nothrow) StoredSettings{});
        if (!stored)
        {
            return StateResult::NoMem;
        }
        nvs_handle_t handle;
        err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
        if (err != ESP_OK)
        {
            return map_esp_err(err);
        }

        StateResult result = readStored(handle, *stored);
        if (result == StateResult::NotFound || result == StateResult::StorageVersionMismatch)
        {
            std::memset(stored.get(), 0, sizeof(*stored));
            result = StateResult::Ok;
        }
        if (result == StateResult::Ok)
        {
            toStored(settings, *stored);
            result = writeStored(handle, *stored);
        }
        nvs_close(handle);
        return result;
    }

    StateResult EspIdfNvsSettingsProvider::saveProvisioning(const core::settings::Settings &settings,
                                                           bool updateApiUrl, bool updateApiKey)
    {
        // SettingsManager::init already opened NVS during boot. During a
        // provisioning write, never use initialization that can erase it.
        auto stored = std::unique_ptr<StoredSettings>(new (std::nothrow) StoredSettings{});
        if (!stored)
        {
            return StateResult::NoMem;
        }

        const auto &wifi = settings.wifi.selected();
        if (wifi.ssid.size() >= sizeof(stored->wifi.ssid) ||
            wifi.password.size() >= sizeof(stored->wifi.password) ||
            (updateApiUrl && settings.api.url.size() >= sizeof(stored->api.url)) ||
            (updateApiKey && settings.api.key.size() >= sizeof(stored->api.key)))
        {
            return StateResult::InvalidArg;
        }

        nvs_handle_t handle;
        const esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
        if (err != ESP_OK)
        {
            return map_esp_err(err);
        }

        StateResult result = readStored(handle, *stored);
        if (result == StateResult::Ok)
        {
            stored->in_config_mode = 0;
            storeWifi(settings.wifi, stored->wifi);
            if (updateApiUrl)
            {
                copyStr(stored->api.url, sizeof(stored->api.url), settings.api.url);
            }
            if (updateApiKey)
            {
                copyStr(stored->api.key, sizeof(stored->api.key), settings.api.key);
            }
            result = writeStored(handle, *stored);
        }
        nvs_close(handle);
        return result;
    }

    StateResult EspIdfNvsSettingsProvider::saveWiFiOnly(const core::settings::WifiConfig &wifi)
    {
        core::settings::WifiConfig normalizedWifi = wifi;
        normalizedWifi.syncSelectedLegacyFields();
        if (!normalizedWifi.isValid())
        {
            return StateResult::InvalidArg;
        }
        esp_err_t err = ensureNvsInit();
        if (err != ESP_OK)
        {
            return map_esp_err(err);
        }
        std::unique_ptr<StoredSettings> stored(new (std::nothrow) StoredSettings{});
        if (!stored)
        {
            return StateResult::NoMem;
        }
        nvs_handle_t handle;
        err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
        if (err != ESP_OK)
        {
            return map_esp_err(err);
        }

        StateResult result = readStored(handle, *stored);
        if (result == StateResult::NotFound || result == StateResult::StorageVersionMismatch)
        {
            std::memset(stored.get(), 0, sizeof(*stored));
            result = StateResult::Ok;
        }
        if (result == StateResult::Ok)
        {
            storeWifi(normalizedWifi, stored->wifi);
            result = writeStored(handle, *stored);
        }
        nvs_close(handle);
        return result;
    }

    iotsmartsys::core::common::StateResult EspIdfNvsSettingsProvider::erase()
    {
        esp_err_t err = ensureNvsInit();
        if (err != ESP_OK)
            return map_esp_err(err);

        nvs_handle_t h;
        err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &h);
        if (err != ESP_OK)
        {
            // _logger->error("EspIdfNvsSettingsProvider", "nvs open failed: %d", (int)err);
            return map_esp_err(err);
        }

        err = nvs_erase_key(h, NVS_KEY);
        if (err == ESP_ERR_NVS_NOT_FOUND)
        {
            // _logger->warn("EspIdfNvsSettingsProvider", "nvs key not found: %d", (int)err);
            err = ESP_OK;
        }

        if (err == ESP_OK)
        {
            // _logger->info("EspIdfNvsSettingsProvider", "nvs key erased successfully");
            err = nvs_commit(h);
        }
        nvs_close(h);
        return map_esp_err(err);
    }
} // namespace iotsmartsys::platform::espressif

#endif // ESP32
