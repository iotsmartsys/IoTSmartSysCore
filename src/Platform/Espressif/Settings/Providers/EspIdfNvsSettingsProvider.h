// Platform/Espressif/Settings/EspIdfNvsSettingsProvider.h
#pragma once

#ifdef ESP32

#include "Contracts/Providers/ISettingsProvider.h"
#include "Contracts/Logging/ILogger.h"

extern "C"
{
#include "nvs.h"
#include "nvs_flash.h"
}

namespace iotsmartsys::platform::espressif
{
    class EspIdfNvsSettingsProvider final : public core::providers::ISettingsProvider
    {
    public:
        EspIdfNvsSettingsProvider();
        ~EspIdfNvsSettingsProvider() override = default;

        iotsmartsys::core::common::StateResult load(core::settings::Settings &out) override;
        iotsmartsys::core::common::StateResult save(const core::settings::Settings &settings) override;
        core::common::StateResult saveProvisioning(const core::settings::Settings &settings,
                                                   bool updateApiUrl, bool updateApiKey) override;
        iotsmartsys::core::common::StateResult saveWiFiOnly(const core::settings::WifiConfig &wifi) override;
        iotsmartsys::core::common::StateResult erase() override;
        bool exists() override;

    private:
        iotsmartsys::core::ILogger *_logger;
        static constexpr const char *NVS_NAMESPACE = "iotsys";
        static constexpr const char *NVS_KEY = "settings";

        static constexpr std::uint32_t STORAGE_VERSION = 8;

        // --- POD storage model (persistível) ---

        struct StoredMqttConfig
        {
            char host[128];
            std::int32_t port; // novo
            char user[256];
            char password[128];
            char protocol[8];
            std::int32_t ttl; // minutos (0 = desativado)
        };

        struct StoredMqttSettings
        {
            StoredMqttConfig primary;
            StoredMqttConfig secondary;
            StoredMqttConfig tertiary;
            char announce_topic[128];
            char command_topic[128];
            char notify_topic[128];
            char profile[16];
        };

        struct StoredFirmwareConfig
        {
            char url[128];
            char manifest[160];
            std::uint8_t verify_sha256;
            char update[8]; // "none", "ota", "auto"
        };

        struct StoredWifiConfig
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

        struct StoredApiConfig
        {
            char url[128];
            char key[128];
            char basic_auth[160];
        };

        struct StoredSettings
        {
            std::uint32_t version;
            std::uint8_t in_config_mode;
            std::uint8_t device_registered;
            std::int32_t logLevel;
            std::int32_t collect_interval_metrics;

            StoredMqttSettings mqtt;
            StoredFirmwareConfig firmware;
            StoredWifiConfig wifi;
            StoredApiConfig api;
        };

        // conversões
        static void toStored(const core::settings::Settings &src, StoredSettings &dst);
        static void fromStored(const StoredSettings &src, core::settings::Settings &dst);

        static core::common::StateResult readStored(nvs_handle_t handle, StoredSettings &out);
        static core::common::StateResult writeStored(nvs_handle_t handle, StoredSettings &settings);
        static void storeWifi(const core::settings::WifiConfig &wifi, StoredWifiConfig &out);

        // helpers
        static void copyStr(char *dst, std::size_t dstSize, const std::string &src);
        static void copyStrIfNotEmpty(char *dst, std::size_t dstSize, const std::string &src);
        static std::string toString(const char *src);

        static esp_err_t ensureNvsInit();
    };
} // namespace iotsmartsys::platform::espressif

#endif // ESP32
