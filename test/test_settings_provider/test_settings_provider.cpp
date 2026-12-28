#include <Arduino.h>
#include <unity.h>

#include <cstdio>
#include <cstring>
#include <memory>
#include <type_traits>

extern "C" {
#include "nvs_flash.h"
#include "esp_err.h"
}

#include "Platform/Espressif/Settings/EspIdfSettingsParser.h"
#include "Platform/Espressif/Settings/Providers/EspIdfNvsSettingsProvider.h"
#include "Contracts/Common/StateResult.h"
#include "Contracts/Settings/Settings.h"

using iotsmartsys::core::common::StateResult;
using iotsmartsys::core::settings::Settings;
using iotsmartsys::platform::espressif::EspIdfSettingsParser;
using iotsmartsys::platform::espressif::EspIdfNvsSettingsProvider;

static const char* kJson = R"json(
{
  "collect_interval_metrics": 120000,
  "mqtt": {
    "primary": {
      "host": "primary.example.invalid",
      "port": 1883,
      "user": "fixture-primary",
      "password": "fixture-primary-password",
      "protocol": "mqtt"
    },
    "secondary": {
      "host": "secondary.example.invalid",
      "port": 8883,
      "user": "fixture-secondary",
      "password": "fixture-secondary-password",
      "protocol": "mqtts",
      "ttl": 30
    },
    "topic": {
      "announce": "smarthome/discovery",
      "command": "device/{device_id}/command",
      "notify": "device/state"
    }
  },
  "prefix_auto_format_properies_json": "mqtt,firmware",
  "firmware": {
    "update": "auto",
    "url": "https://firmware.example.invalid/s3",
    "verifysha256": true,
    "manifest": "/firmwares/SmartHome-Firmwares/glp_meter_esp32/latest.json"
  }
}
)json";

void setUp(void)
{
  EspIdfNvsSettingsProvider provider;
  TEST_ASSERT_TRUE(provider.erase() == StateResult::Ok);
}

void tearDown(void) {}

void test_settings_parse_save_load_roundtrip()
{
    EspIdfSettingsParser parser;
    EspIdfNvsSettingsProvider provider;

    // 1) Parse
    Settings parsed;
    const StateResult perr = parser.parse(kJson, parsed);
    TEST_ASSERT_EQUAL(static_cast<int>(StateResult::Ok), static_cast<int>(perr));

    // 2) Valida parse (campos críticos)
    TEST_ASSERT_EQUAL_INT(120000, parsed.collect_interval_metrics);

    TEST_ASSERT_EQUAL_STRING("primary.example.invalid", parsed.mqtt.primary.host.c_str());
    TEST_ASSERT_EQUAL_INT(1883, parsed.mqtt.primary.port);
    TEST_ASSERT_EQUAL_STRING("fixture-primary", parsed.mqtt.primary.user.c_str());
    TEST_ASSERT_EQUAL_STRING("fixture-primary-password", parsed.mqtt.primary.password.c_str());
    TEST_ASSERT_EQUAL_STRING("mqtt", parsed.mqtt.primary.protocol.c_str());

    TEST_ASSERT_EQUAL_STRING("secondary.example.invalid", parsed.mqtt.secondary.host.c_str());
    TEST_ASSERT_EQUAL_INT(8883, parsed.mqtt.secondary.port);
    TEST_ASSERT_EQUAL_STRING("fixture-secondary", parsed.mqtt.secondary.user.c_str());
    TEST_ASSERT_EQUAL_STRING("fixture-secondary-password", parsed.mqtt.secondary.password.c_str());
    TEST_ASSERT_EQUAL_STRING("mqtts", parsed.mqtt.secondary.protocol.c_str());
    TEST_ASSERT_EQUAL_INT(30, parsed.mqtt.secondary.ttl);

    TEST_ASSERT_EQUAL_STRING("smarthome/discovery", parsed.mqtt.announce_topic.c_str());
    TEST_ASSERT_EQUAL_STRING("device/{device_id}/command", parsed.mqtt.command_topic.c_str());
    TEST_ASSERT_EQUAL_STRING("device/state", parsed.mqtt.notify_topic.c_str());

    TEST_ASSERT_EQUAL_STRING("https://firmware.example.invalid/s3", parsed.firmware.url.c_str());
    TEST_ASSERT_EQUAL_STRING("/firmwares/SmartHome-Firmwares/glp_meter_esp32/latest.json", parsed.firmware.manifest.c_str());
    TEST_ASSERT_TRUE(parsed.firmware.verify_sha256);
    TEST_ASSERT_EQUAL_STRING("auto", parsed.firmware.update.c_str());

    // 3) Save
    TEST_ASSERT_EQUAL(static_cast<int>(StateResult::Ok), static_cast<int>(provider.save(parsed)));
    TEST_ASSERT_TRUE(provider.exists());

    // 4) Load
    Settings loaded;
    const StateResult lerr = provider.load(loaded);
    TEST_ASSERT_EQUAL(static_cast<int>(StateResult::Ok), static_cast<int>(lerr));

    // 5) Compara alguns campos (roundtrip)
    TEST_ASSERT_EQUAL_INT(parsed.collect_interval_metrics, loaded.collect_interval_metrics);

    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.primary.host.c_str(), loaded.mqtt.primary.host.c_str());
    TEST_ASSERT_EQUAL_INT(parsed.mqtt.primary.port, loaded.mqtt.primary.port);
    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.primary.user.c_str(), loaded.mqtt.primary.user.c_str());
    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.primary.password.c_str(), loaded.mqtt.primary.password.c_str());
    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.primary.protocol.c_str(), loaded.mqtt.primary.protocol.c_str());

    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.secondary.host.c_str(), loaded.mqtt.secondary.host.c_str());
    TEST_ASSERT_EQUAL_INT(parsed.mqtt.secondary.port, loaded.mqtt.secondary.port);
    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.secondary.user.c_str(), loaded.mqtt.secondary.user.c_str());
    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.secondary.password.c_str(), loaded.mqtt.secondary.password.c_str());
    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.secondary.protocol.c_str(), loaded.mqtt.secondary.protocol.c_str());
    TEST_ASSERT_EQUAL_INT(parsed.mqtt.secondary.ttl, loaded.mqtt.secondary.ttl);

    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.announce_topic.c_str(), loaded.mqtt.announce_topic.c_str());
    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.command_topic.c_str(), loaded.mqtt.command_topic.c_str());
    TEST_ASSERT_EQUAL_STRING(parsed.mqtt.notify_topic.c_str(), loaded.mqtt.notify_topic.c_str());

    TEST_ASSERT_EQUAL_STRING(parsed.firmware.url.c_str(), loaded.firmware.url.c_str());
    TEST_ASSERT_EQUAL_STRING(parsed.firmware.manifest.c_str(), loaded.firmware.manifest.c_str());
    TEST_ASSERT_EQUAL(parsed.firmware.verify_sha256, loaded.firmware.verify_sha256);
    TEST_ASSERT_EQUAL_STRING(parsed.firmware.update.c_str(), loaded.firmware.update.c_str());

    // 6) Erase
    TEST_ASSERT_EQUAL(static_cast<int>(StateResult::Ok), static_cast<int>(provider.erase()));
    TEST_ASSERT_FALSE(provider.exists());
}

namespace
{
    using iotsmartsys::core::settings::MqttConfig;

    template <std::size_t UserSize, std::size_t PasswordSize>
    struct BrokerFixture
    {
        char host[128];
        std::int32_t port;
        char user[UserSize];
        char password[PasswordSize];
        char protocol[8];
        std::int32_t ttl;
    };

    template <std::size_t Brokers, std::size_t UserSize, std::size_t PasswordSize>
    struct MqttFixture
    {
        BrokerFixture<UserSize, PasswordSize> broker[Brokers];
        char announce[128];
        char command[128];
        char notify[128];
        char profile[16];
    };

    struct LegacyWifiFixture
    {
        char ssid[64];
        char password[64];
    };

    struct ProfileWifiFixture
    {
        LegacyWifiFixture profiles[3];
        char profile[16];
        char ssid[64];
        char password[64];
    };

    template <std::size_t Brokers, typename Wifi, std::size_t UserSize = 64, std::size_t PasswordSize = 64>
    struct FixtureBody
    {
        MqttFixture<Brokers, UserSize, PasswordSize> mqtt;
        struct
        {
            char url[128];
            char manifest[160];
            std::uint8_t verify;
            char update[8];
        } firmware;
        Wifi wifi;
        struct
        {
            char url[128];
            char key[128];
            char basicAuth[160];
        } api;
    };

    template <typename Body>
    struct LegacyFixture
    {
        std::uint32_t version;
        std::uint8_t configMode;
        std::uint8_t registered;
        std::int32_t logLevel;
        Body body;
    };

    template <typename Body>
    struct IntervalFixture
    {
        std::uint32_t version;
        std::uint8_t configMode;
        std::uint8_t registered;
        std::int32_t logLevel;
        std::int32_t interval;
        Body body;
    };

    using V3V4 = LegacyFixture<FixtureBody<2, LegacyWifiFixture>>;
    using V5 = LegacyFixture<FixtureBody<3, LegacyWifiFixture>>;
    using V6 = LegacyFixture<FixtureBody<3, ProfileWifiFixture>>;
    using V7 = IntervalFixture<FixtureBody<3, ProfileWifiFixture>>;
    using V8 = IntervalFixture<FixtureBody<3, ProfileWifiFixture, 256, 128>>;
    static_assert(sizeof(V3V4) == 1800);
    static_assert(sizeof(V5) == 2072);
    static_assert(sizeof(V6) == 2472);
    static_assert(sizeof(V7) == 2476);
    static_assert(sizeof(V8) == 3244);

    void seedBlob(const void *data, std::size_t size)
    {
        nvs_handle_t handle;
        TEST_ASSERT_EQUAL(ESP_OK, nvs_open("iotsys", NVS_READWRITE, &handle));
        TEST_ASSERT_EQUAL(ESP_OK, nvs_set_blob(handle, "settings", data, size));
        TEST_ASSERT_EQUAL(ESP_OK, nvs_commit(handle));
        nvs_close(handle);
    }

    void readBlob(void *data, std::size_t expectedSize)
    {
        nvs_handle_t handle;
        TEST_ASSERT_EQUAL(ESP_OK, nvs_open("iotsys", NVS_READONLY, &handle));
        std::size_t size = expectedSize;
        TEST_ASSERT_EQUAL(ESP_OK, nvs_get_blob(handle, "settings", data, &size));
        nvs_close(handle);
        TEST_ASSERT_EQUAL_UINT32(expectedSize, size);
    }

    void assertSettings(const Settings &expected, const Settings &actual)
    {
        TEST_ASSERT_FALSE(expected.mqtt.hasChanged(actual.mqtt));
        TEST_ASSERT_FALSE(expected.wifi.hasChanged(actual.wifi));
        TEST_ASSERT_FALSE(expected.firmware.hasChanged(actual.firmware));
        TEST_ASSERT_FALSE(expected.api.hasChanged(actual.api));
        TEST_ASSERT_EQUAL(expected.in_config_mode, actual.in_config_mode);
        TEST_ASSERT_EQUAL(expected.device_registered, actual.device_registered);
        TEST_ASSERT_EQUAL_INT(expected.logLevel, actual.logLevel);
        TEST_ASSERT_EQUAL_INT(expected.collect_interval_metrics, actual.collect_interval_metrics);
    }

    template <typename Fixture>
    void assertPersistedLegacyFields(const Fixture &original, const V8 &persisted, bool wifiOnly)
    {
        const auto &old = original.body;
        const auto &now = persisted.body;
        TEST_ASSERT_EQUAL_UINT32(8, persisted.version);
        TEST_ASSERT_EQUAL(original.configMode, persisted.configMode);
        TEST_ASSERT_EQUAL(original.registered, persisted.registered);
        TEST_ASSERT_EQUAL(original.logLevel, persisted.logLevel);
        TEST_ASSERT_EQUAL_INT(original.version >= 7 ? 120000 : wifiOnly ? 0 : 60000, persisted.interval);

        std::size_t index = 0;
        for (const auto &broker : old.mqtt.broker)
        {
            const auto &saved = now.mqtt.broker[index];
            TEST_ASSERT_TRUE(std::strcmp(saved.host, broker.host) == 0);
            TEST_ASSERT_TRUE(std::strcmp(saved.user, broker.user) == 0);
            const std::string password = index == 0 && !wifiOnly
                ? std::string(65, 'a') : broker.password;
            TEST_ASSERT_TRUE(password == saved.password);
            TEST_ASSERT_TRUE(std::strcmp(saved.protocol, broker.protocol) == 0);
            TEST_ASSERT_EQUAL(broker.port, saved.port);
            TEST_ASSERT_EQUAL(broker.ttl, saved.ttl);
            ++index;
        }
        TEST_ASSERT_TRUE(std::strcmp(now.mqtt.announce, old.mqtt.announce) == 0);
        TEST_ASSERT_TRUE(std::strcmp(now.mqtt.command, old.mqtt.command) == 0);
        TEST_ASSERT_TRUE(std::strcmp(now.mqtt.notify, old.mqtt.notify) == 0);
        const char *mqttProfile = original.version == 4 && !wifiOnly ? "primary" : old.mqtt.profile;
        TEST_ASSERT_TRUE(std::strcmp(now.mqtt.profile, mqttProfile) == 0);
        TEST_ASSERT_TRUE(std::strcmp(now.api.url, old.api.url) == 0);
        TEST_ASSERT_TRUE(std::strcmp(now.api.key, old.api.key) == 0);
        const char clearedBasic[sizeof(now.api.basicAuth)]{};
        TEST_ASSERT_EQUAL_MEMORY(clearedBasic, now.api.basicAuth, sizeof(clearedBasic));
        TEST_ASSERT_TRUE(std::strcmp(now.firmware.url, old.firmware.url) == 0);
        TEST_ASSERT_TRUE(std::strcmp(now.firmware.manifest, old.firmware.manifest) == 0);
        TEST_ASSERT_TRUE(std::strcmp(now.firmware.update, old.firmware.update) == 0);
        TEST_ASSERT_EQUAL(old.firmware.verify, now.firmware.verify);

        if (wifiOnly)
        {
            TEST_ASSERT_TRUE(std::strcmp(now.wifi.profiles[0].ssid, "fixture-updated-ssid") == 0);
            TEST_ASSERT_TRUE(std::strcmp(now.wifi.profiles[0].password, "fixture-updated-password") == 0);
            TEST_ASSERT_TRUE(std::strcmp(now.wifi.profile, "primary") == 0);
        }
        else if constexpr (!std::is_same<Fixture, V3V4>::value && !std::is_same<Fixture, V5>::value)
        {
            TEST_ASSERT_TRUE(std::memcmp(now.wifi.profiles, old.wifi.profiles, sizeof(old.wifi.profiles)) == 0);
            TEST_ASSERT_TRUE(std::strcmp(now.wifi.profile, old.wifi.profile) == 0);
        }
        else
        {
            TEST_ASSERT_TRUE(std::strcmp(now.wifi.ssid, old.wifi.ssid) == 0);
            TEST_ASSERT_TRUE(std::strcmp(now.wifi.password, old.wifi.password) == 0);
        }
    }

    template <typename Fixture>
    void verifyLegacyMigration(Fixture &original, bool wifiOnly)
    {
        const std::size_t brokerCount = sizeof(original.body.mqtt.broker) / sizeof(original.body.mqtt.broker[0]);
        original.configMode = 1;
        original.logLevel = 3;
        for (std::size_t i = 0; i < brokerCount; ++i)
        {
            auto &broker = original.body.mqtt.broker[i];
            // Include a dormant broker with settings despite its missing host.
            if (i != 1)
            {
                std::snprintf(broker.host, sizeof(broker.host), "broker-%u.example.invalid", static_cast<unsigned>(i));
            }
            broker.port = 1883 + static_cast<int>(i);
            std::snprintf(broker.user, sizeof(broker.user), "fixture-user-%u", static_cast<unsigned>(i));
            std::snprintf(broker.password, sizeof(broker.password), "fixture-password-%u", static_cast<unsigned>(i));
            std::strcpy(broker.protocol, "mqtt");
            broker.ttl = 30 + static_cast<int>(i);
        }
        std::strcpy(original.body.mqtt.announce, "fixture/announce");
        std::strcpy(original.body.mqtt.command, "fixture/command");
        std::strcpy(original.body.mqtt.notify, "fixture/notify");
        if (original.version >= 5)
        {
            std::strcpy(original.body.mqtt.profile, "secondary");
        }
        std::strcpy(original.body.firmware.url, "https://firmware.example.invalid");
        std::strcpy(original.body.firmware.manifest, "/{env_id}/latest.json");
        original.body.firmware.verify = 1;
        std::strcpy(original.body.firmware.update, "auto");
        std::strcpy(original.body.api.url, "https://api.example.invalid");
        std::strcpy(original.body.api.key, "fixture-key");
        std::strcpy(original.body.api.basicAuth, "fixture-auth");
        std::strcpy(original.body.wifi.ssid, "fixture-legacy-ssid");
        std::strcpy(original.body.wifi.password, "fixture-wifi-password");

        EspIdfNvsSettingsProvider provider;
        seedBlob(&original, sizeof(original));
        TEST_ASSERT_TRUE(provider.exists());
        Settings expected{};
        TEST_ASSERT_TRUE(provider.load(expected) == StateResult::Ok);
        TEST_ASSERT_TRUE(expected.in_config_mode);
        TEST_ASSERT_FALSE(expected.device_registered);
        TEST_ASSERT_TRUE(expected.api.basic_auth.empty());
        TEST_ASSERT_EQUAL_INT(3, static_cast<int>(expected.logLevel));
        TEST_ASSERT_EQUAL_INT(original.version >= 7 ? 120000 : 60000, expected.collect_interval_metrics);
        TEST_ASSERT_TRUE(expected.mqtt.primary.user == original.body.mqtt.broker[0].user);
        TEST_ASSERT_TRUE(expected.mqtt.secondary.password == original.body.mqtt.broker[1].password);
        TEST_ASSERT_TRUE(expected.mqtt.profile == (original.version == 3 ? "" : original.version == 4 ? "primary" : "secondary"));
        auto unchanged = std::make_unique<Fixture>();
        readBlob(unchanged.get(), sizeof(Fixture));
        TEST_ASSERT_TRUE(std::memcmp(&original, unchanged.get(), sizeof(original)) == 0);
        unchanged.reset();

        if (wifiOnly)
        {
            expected.wifi = {};
            expected.wifi.primary.ssid = "fixture-updated-ssid";
            expected.wifi.primary.password = "fixture-updated-password";
            expected.wifi.syncSelectedLegacyFields();
            TEST_ASSERT_TRUE(provider.saveWiFiOnly(expected.wifi) == StateResult::Ok);
        }
        else
        {
            Settings update = expected;
            update.mqtt.primary.password = std::string(65, 'a');
            // Exercise fields that the full write deliberately leaves untouched.
            update.mqtt.secondary = {};
            update.firmware.url.clear();
            update.firmware.manifest.clear();
            update.firmware.update = "auto";
            update.api = {};
            update.api.basic_auth = "fixture-ignored-input";
            update.device_registered = !original.registered;
            update.wifi = {};
            TEST_ASSERT_TRUE(provider.save(update) == StateResult::Ok);
            expected.mqtt.primary.password = update.mqtt.primary.password;
        }

        // v8 uses the normal primary default when the v3 selector was empty.
        if (original.version == 3)
        {
            expected.mqtt.profile = "primary";
        }
        Settings migrated{};
        TEST_ASSERT_TRUE(provider.load(migrated) == StateResult::Ok);
        assertSettings(expected, migrated);
        TEST_ASSERT_TRUE(migrated.api.basic_auth.empty());

        auto persisted = std::make_unique<V8>();
        readBlob(persisted.get(), sizeof(V8));
        assertPersistedLegacyFields(original, *persisted, wifiOnly);
        TEST_ASSERT_TRUE(provider.erase() == StateResult::Ok);
        TEST_ASSERT_FALSE(provider.exists());
    }

    void test_credential_capacity_all_brokers()
    {
        EspIdfNvsSettingsProvider provider;
        const std::size_t lengths[] = {64, 65, 127};
        for (std::size_t pass = 0; pass < 3; ++pass)
        {
            Settings input{};
            MqttConfig *const brokers[] = {&input.mqtt.primary, &input.mqtt.secondary, &input.mqtt.tertiary};
            for (std::size_t i = 0; i < 3; ++i)
            {
                brokers[i]->host = "broker-" + std::to_string(i) + ".example.invalid";
                brokers[i]->user = std::string(253, static_cast<char>('a' + i)) + "\xc3\xa9";
                brokers[i]->password = std::string(lengths[(pass + i) % 3], static_cast<char>('A' + i));
            }
            TEST_ASSERT_TRUE(provider.save(input) == StateResult::Ok);
            Settings loaded{};
            TEST_ASSERT_TRUE(provider.load(loaded) == StateResult::Ok);
            TEST_ASSERT_FALSE(input.mqtt.hasChanged(loaded.mqtt));

            Settings candidate = loaded;
            candidate.applyChanges(input);
            TEST_ASSERT_FALSE(candidate.hasChanges());

            input.wifi.primary.ssid = "fixture-v8-ssid";
            input.wifi.primary.password = "fixture-v8-wifi-password";
            TEST_ASSERT_TRUE(provider.saveWiFiOnly(input.wifi) == StateResult::Ok);
            TEST_ASSERT_TRUE(provider.load(loaded) == StateResult::Ok);
            TEST_ASSERT_FALSE(input.mqtt.hasChanged(loaded.mqtt));
        }
    }

    template <typename Fixture>
    void verifyBothWrites(std::uint32_t version)
    {
        for (bool registered : {false, true})
        {
            if (registered && version < 5)
            {
                continue;
            }
            for (bool wifiOnly : {false, true})
            {
                auto fixture = std::make_unique<Fixture>();
                fixture->version = version;
                fixture->registered = registered;
                if constexpr (std::is_same<Fixture, V7>::value || std::is_same<Fixture, V8>::value)
                {
                    fixture->interval = 120000;
                }
                if constexpr (!std::is_same<Fixture, V3V4>::value && !std::is_same<Fixture, V5>::value)
                {
                    std::strcpy(fixture->body.wifi.profile, "tertiary");
                    for (std::size_t i = 0; i < 3; ++i)
                    {
                        auto &profile = fixture->body.wifi.profiles[i];
                        std::snprintf(profile.ssid, sizeof(profile.ssid), "fixture-profile-%u", static_cast<unsigned>(i));
                        std::snprintf(profile.password, sizeof(profile.password), "fixture-network-%u", static_cast<unsigned>(i));
                    }
                }
                verifyLegacyMigration(*fixture, wifiOnly);
            }
        }
    }

    void test_legacy_migration_full_and_wifi_only()
    {
        verifyBothWrites<V3V4>(3);
        verifyBothWrites<V3V4>(4);
        verifyBothWrites<V5>(5);
        verifyBothWrites<V6>(6);
        verifyBothWrites<V7>(7);
        verifyBothWrites<V8>(8);
    }

    void test_reject_incompatible_size_and_version()
    {
        EspIdfNvsSettingsProvider provider;
        auto fixture = std::make_unique<V7>();
        fixture->version = 8;
        seedBlob(fixture.get(), sizeof(V7));
        Settings settings{};
        TEST_ASSERT_TRUE(provider.load(settings) == StateResult::StorageVersionMismatch);
    }
}

void setup()
{
  delay(200);
  UNITY_BEGIN();
  RUN_TEST(test_settings_parse_save_load_roundtrip);
  RUN_TEST(test_credential_capacity_all_brokers);
  RUN_TEST(test_legacy_migration_full_and_wifi_only);
  RUN_TEST(test_reject_incompatible_size_and_version);
  UNITY_END();
}

void loop() {}
