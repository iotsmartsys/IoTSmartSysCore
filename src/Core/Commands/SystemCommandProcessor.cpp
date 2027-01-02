#include "SystemCommandProcessor.h"
#include "Arduino.h"
#include "Config/BuildConfig.h"
#include "esp_attr.h"
#include <utility>

#include "esp_wifi.h"
#include "esp_system.h"
#include "driver/gpio.h"

namespace iotsmartsys::core
{
#if IOTSMARTSYS_HAS_PROVISIONING_CHANNEL
    namespace
    {
        constexpr uint32_t kProvisioningRequest = 0x50B79A16;
        RTC_NOINIT_ATTR volatile uint32_t provisioningRequest;
    }
#endif

    bool SystemCommandProcessor::consumeProvisioningRequest()
    {
#if IOTSMARTSYS_HAS_PROVISIONING_CHANNEL
        const bool requested = provisioningRequest == kProvisioningRequest &&
                               esp_reset_reason() == ESP_RST_SW;
        provisioningRequest = 0;
        return requested;
#else
        return false;
#endif
    }

    SystemCommandProcessor::SystemCommandProcessor(ILogger &logger, PublishAcceptance publish,
                                                   AcceptanceDelivered delivered)
        : _logger(logger), _publishAcceptance(std::move(publish)),
          _acceptanceDelivered(std::move(delivered))
    {
    }

    bool SystemCommandProcessor::handleProvisioningRestart()
    {
        constexpr uint32_t kAcceptanceWaitMs = 2000;
        if (!_provisioningRestartPending.load(std::memory_order_acquire))
        {
            return false;
        }

        if (_acceptancePacketId <= 0)
        {
            _logger.warn("Provisioning", "Acceptance could not be queued. Continuing with restart.");
        }
        else if (_acceptanceDelivered && _acceptanceDelivered(_acceptancePacketId))
        {
            _logger.info("Provisioning", "Broker acknowledged acceptance. Continuing with restart.");
        }
        else if (millis() - _acceptanceStartedAtMs < kAcceptanceWaitMs)
        {
            return true;
        }
        else
        {
            _logger.warn("Provisioning", "Wait for acceptance PUBACK expired. Continuing with restart.");
        }

        restartSafely();
        return true;
    }

    bool SystemCommandProcessor::process(const DeviceCommand &command)
    {
       // _logger.warn("SystemCommandProcessor: Processing system command.");
        switch (command.getSystemCommand())
        {
        case SystemCommands::REBOOT:
           // _logger.warn("SystemCommandProcessor: Executing REBOOT command.");
            delay(1000); // Pequeno atraso para garantir que o log seja enviado
            full_soft_powercycle_restart();
            return true;
            break;
        case SystemCommands::FACTORY_RESET:
           // _logger.info("SystemCommandProcessor: Executing FACTORY_RESET command.");
            /* code for factory reset */
            return true;
            break;
        case SystemCommands::UPDATE_FIRMWARE:
           // _logger.info("SystemCommandProcessor: Executing UPDATE_FIRMWARE command.");
            /* code for update firmware */
            return true;
            break;
        case SystemCommands::START_PROVISIONING:
#if IOTSMARTSYS_HAS_PROVISIONING_CHANNEL
            if (!_provisioningRequested.test_and_set())
            {
                _logger.info("Provisioning", "START_PROVISIONING accepted for the next boot.");
                provisioningRequest = kProvisioningRequest;
                _acceptanceStartedAtMs = millis();
                _acceptancePacketId = _publishAcceptance ? _publishAcceptance(command) : -1;
                if (_acceptancePacketId > 0)
                {
                    _logger.info("Provisioning", "Acceptance queued with QoS 1.");
                }
                _provisioningRestartPending.store(true, std::memory_order_release);
            }
            return true;
#else
            _logger.warn("Provisioning", "START_PROVISIONING rejected: no provisioning channel in this build.");
            return false;
#endif
        default:
           // _logger.warn("SystemCommandProcessor: Unknown system command received.");
            return false;
            break;
        }
    }

    void SystemCommandProcessor::reset_all_gpio_safely()
    {
        // Ajuste se você quiser excluir pinos usados por USB/UART/etc.
        for (int pin = 0; pin < GPIO_NUM_MAX; pin++)
        {
            // Alguns pinos podem não existir/ser inválidos em certas variantes
            gpio_num_t g = (gpio_num_t)pin;
            gpio_reset_pin(g);
            gpio_set_direction(g, GPIO_MODE_DISABLE); // "hi-z" / desabilita saída
        }
    }

    void SystemCommandProcessor::full_soft_powercycle_restart()
    {
        _logger.warn("SystemCommandProcessor", "Restart requested. Stopping WiFi before esp_restart().");
        delay(250);

        esp_wifi_stop();
        esp_wifi_deinit();

        _logger.warn("SystemCommandProcessor", "Calling esp_restart() now.");
        delay(250);
        esp_restart();
    }

    void SystemCommandProcessor::restartSafely()
    {
        _logger.warn("SystemCommandProcessor", "Performing safe restart.");
        full_soft_powercycle_restart();
    }
} // namespace iotsmartsys::core
