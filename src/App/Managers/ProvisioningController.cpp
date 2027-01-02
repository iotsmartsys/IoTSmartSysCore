#include "App/Managers/ProvisioningController.h"

#include "Contracts/Settings/Settings.h"
#include "Core/Providers/ServiceManager.h"
#if IOTSMARTSYS_PROVISIONING_ENABLED && defined(BLE_PROVISIONING_CHANNEL_ENABLE) && (BLE_PROVISIONING_CHANNEL_ENABLE != 0)
#include "Platform/Espressif/Provisioning/BleProvisioningChannel.h"
#endif
#if IOTSMARTSYS_PROVISIONING_ENABLED && defined(WEB_PORTAL_PROVISIONING_CHANNEL_ENABLE) && (WEB_PORTAL_PROVISIONING_CHANNEL_ENABLE != 0)
#include "Platform/Arduino/Provisioning/WebPortalProvisioningChannel.h"
#endif

namespace iotsmartsys::app
{
    // BCS-026: the controlled restart and the success status/log are strictly
    // downstream of a successful SettingsManager::save(). A failed save is
    // logged as a failure, schedules no restart and leaves a further attempt
    // possible.
    bool ProvisioningController::completeProvisioning(const core::provisioning::DeviceConfig &cfg,
                                                      const SettingsSaver &save,
                                                      const RestartScheduler &scheduleRestart,
                                                      core::ILogger &logger,
                                                      const core::settings::Settings *existing)
    {
        logger.info("Provisioning", "Configuration received. Attempting to persist settings.");

        core::settings::Settings newSettings{};
        if (existing)
        {
            newSettings = *existing;
            newSettings.wifi.syncSelectedLegacyFields();
        }

        newSettings.in_config_mode = false;
        newSettings.wifi.ssid = cfg.wifi.ssid ? cfg.wifi.ssid : "";
        newSettings.wifi.password = cfg.wifi.password ? cfg.wifi.password : "";
        if (cfg.wifi.profile)
        {
            newSettings.wifi.profile = cfg.wifi.profile;
        }
        if (newSettings.wifi.profile == "secondary")
        {
            newSettings.wifi.secondary.ssid = newSettings.wifi.ssid;
            newSettings.wifi.secondary.password = newSettings.wifi.password;
        }
        else if (newSettings.wifi.profile == "tertiary")
        {
            newSettings.wifi.tertiary.ssid = newSettings.wifi.ssid;
            newSettings.wifi.tertiary.password = newSettings.wifi.password;
        }
        else
        {
            newSettings.wifi.profile = "primary";
            newSettings.wifi.primary.ssid = newSettings.wifi.ssid;
            newSettings.wifi.primary.password = newSettings.wifi.password;
        }
        if (cfg.deviceApiUrl)
        {
            newSettings.api.url = cfg.deviceApiUrl;
        }
        if (cfg.deviceApiKey)
        {
            newSettings.api.key = cfg.deviceApiKey;
        }
        if (existing && ((existing->isValidApiConfig() && !newSettings.isValidApiConfig()) ||
                         (existing->isValidWifiConfig() &&
                          (newSettings.wifi.ssid.empty() || newSettings.wifi.password.empty()))))
        {
            logger.warn("Provisioning", "Configuration rejected: invalid Wi-Fi or API settings.");
            return false;
        }

        if (!save || !save(newSettings))
        {
            logger.error("Provisioning save failed. No restart scheduled; the configuration can be sent again.");
            return false;
        }

        if (scheduleRestart)
        {
            scheduleRestart();
        }
        logger.info("Provisioning saved. Scheduling restart in 3s.");
        return true;
    }

#if IOTSMARTSYS_PROVISIONING_ENABLED
    ProvisioningController::ProvisioningController(core::ILogger &logger,
                                                   core::WiFiManager &wifi,
                                                   platform::espressif::providers::DeviceIdentityProvider &deviceIdentityProvider)
        : logger_(logger),
          wifi_(wifi),
          deviceIdentityProvider_(deviceIdentityProvider)
    {
    }

    void ProvisioningController::begin(bool remote)
    {
        if (isActive())
        {
            return;
        }
        setupProvisioning(remote);
#if IOTSMARTSYS_PROVISIONING_ENABLED
        if (!provisioningTaskRunning_)
        {
            BaseType_t ok = xTaskCreate(&ProvisioningController::provisioningTaskEntry,
                                        "provisioning",
                                        4096,
                                        this,
                                        4,
                                        &provisioningTask_);
            if (ok == pdPASS)
            {
                provisioningTaskRunning_ = true;
            }
            else
            {
                provisioningTask_ = nullptr;
                provisioningTaskRunning_ = false;
                logger_.warn("Provisioning task creation failed; falling back to main loop handling.");
            }
        }
#endif
    }

    void ProvisioningController::handle()
    {
        if (!provManager_)
        {
            return;
        }
#if IOTSMARTSYS_PROVISIONING_ENABLED
        if (provisioningTaskRunning_)
        {
            return;
        }
#endif
        provManager_->handle();
    }

    bool ProvisioningController::isActive() const
    {
        return inConfigMode_ && provManager_;
    }

    void ProvisioningController::setupProvisioning(bool remote)
    {
       //  logger_.info("--------------------------------------------------------");
       //  logger_.info("Entering in Config Mode - Starting Provisioning Manager");
       //  logger_.info("--------------------------------------------------------");
        provManager_ = new core::provisioning::ProvisioningManager();

#if defined(BLE_PROVISIONING_CHANNEL_ENABLE) && (BLE_PROVISIONING_CHANNEL_ENABLE != 0)
        bleChannel_ = new core::provisioning::BleProvisioningChannel(logger_, wifi_);
        provManager_->registerChannel(*bleChannel_);
#endif

#if defined(WEB_PORTAL_PROVISIONING_CHANNEL_ENABLE) && (WEB_PORTAL_PROVISIONING_CHANNEL_ENABLE != 0)
        webPortalChannel_ = new core::provisioning::WebPortalProvisioningChannel(wifi_, logger_, deviceIdentityProvider_);
        provManager_->registerChannel(*webPortalChannel_);
#endif

        provManager_->onProvisioningCompleted([this](const core::provisioning::DeviceConfig &cfg)
        {
            auto &settingsManager = core::ServiceManager::instance().settingsManager();
            core::settings::Settings existing{};
            const bool hasSettings = settingsManager.copyCurrent(existing);
            return completeProvisioning(
                cfg,
                [&settingsManager, &cfg, hasSettings](const core::settings::Settings &settings)
                {
                    if (!hasSettings)
                    {
                        return settingsManager.save(settings);
                    }
                    return settingsManager.saveProvisioning(settings, cfg.deviceApiUrl != nullptr,
                                                           cfg.deviceApiKey != nullptr);
                },
                [this]() { provManager_->scheduleRestart(kProvisioningRestartDelayMs); },
                logger_,
                hasSettings ? &existing : nullptr);
        });

        if (remote)
        {
            logger_.info("Provisioning", "Remote session started. Timeout: 300 seconds.");
        }
        provManager_->begin(logger_, remote ? 300000 : 0);
        inConfigMode_ = true;
    }

#if IOTSMARTSYS_PROVISIONING_ENABLED
    void ProvisioningController::provisioningTaskEntry(void *arg)
    {
        auto *self = static_cast<ProvisioningController *>(arg);
        if (self)
        {
            self->provisioningTaskLoop();
        }
        vTaskDelete(nullptr);
    }

    void ProvisioningController::provisioningTaskLoop()
    {
        while (inConfigMode_ && provManager_)
        {
            provManager_->handle();
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        provisioningTaskRunning_ = false;
        provisioningTask_ = nullptr;
    }
#endif
#else
    ProvisioningController::ProvisioningController(core::ILogger &logger,
                                                   core::WiFiManager &wifi,
                                                   platform::espressif::providers::DeviceIdentityProvider &deviceIdentityProvider)
        : logger_(logger),
          wifi_(wifi),
          deviceIdentityProvider_(deviceIdentityProvider)
    {
    }

    void ProvisioningController::begin(bool)
    {
    }

    void ProvisioningController::handle()
    {
    }

    bool ProvisioningController::isActive() const
    {
        return false;
    }

    void ProvisioningController::setupProvisioning(bool)
    {
    }
#endif
} // namespace iotsmartsys::app
