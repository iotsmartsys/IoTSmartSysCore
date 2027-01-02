#include <Arduino.h>
#include "Core/Provisioning/ProvisioningManager.h"

namespace iotsmartsys::core::provisioning
{

    void ProvisioningManager::registerChannel(IProvisioningChannel &channel)
    {
        _channels.push_back(&channel);

        channel.onConfigReceived([this](const DeviceConfig &cfg)
                                 { return handleNewConfig(cfg); });

        channel.onStatusChanged([this, &channel](ProvisioningStatus status, const char *message)
                                { handleChannelStatusInternal(&channel, status, message); });
    }

    void ProvisioningManager::begin(ILogger &logger, uint32_t timeoutMs)
    {
        _logger = &logger;
        _timeoutMs = timeoutMs;
        _startedAtMs = millis();
        startHighestPriorityChannels();
    }

    bool ProvisioningManager::deadlineReached() const
    {
        return _timeoutMs != 0 && millis() - _startedAtMs >= _timeoutMs;
    }

    void ProvisioningManager::handle()
    {
        State state = _state.load();
        if (state == State::Completed)
        {
            if (_restartPending && static_cast<int32_t>(millis() - _restartAtMs) >= 0)
            {
                stopAllChannels();
                ESP.restart();
            }
            return;
        }

        if (state != State::Waiting)
        {
            return;
        }
        if (deadlineReached())
        {
            if (_state.compare_exchange_strong(state, State::Expired))
            {
                _logger->warn("Provisioning", "Remote session expired. Restarting with existing settings.");
                ESP.restart();
            }
            return;
        }

        for (auto *ch : _channels)
        {
            if (ch && ch->isActive())
            {
                ch->loop();
            }
        }
    }

    void ProvisioningManager::stop()
    {
        stopAllChannels();
        _state.store(State::Waiting);
        _restartPending = false;
    }

    void ProvisioningManager::scheduleRestart(uint32_t delayMs)
    {
        _restartPending = true;
        _restartAtMs = millis() + delayMs;
    }

    bool ProvisioningManager::handleNewConfig(const DeviceConfig &cfg)
    {
        State expected = State::Waiting;
        if (!_state.compare_exchange_strong(expected, State::Saving))
        {
            return false;
        }
        if (deadlineReached())
        {
            _state.store(State::Waiting);
            return false;
        }

        const bool saved = _completedCb && _completedCb(cfg);
        _state.store(saved ? State::Completed : State::Waiting);
        return saved;
    }

    void ProvisioningManager::handleChannelStatusInternal(IProvisioningChannel *channel,
                                                          ProvisioningStatus status,
                                                          const char *message)
    {
        if (_statusCb && channel)
        {
            _statusCb(*channel, status, message);
        }

        if (message)
        {
            if (_logger)
                _logger->info("Provisioning", "%s", message);
        }
    }

    void ProvisioningManager::startHighestPriorityChannels()
    {
        if (_channels.empty())
        {
            return;
        }

        uint8_t maxPriority = 0;
        for (auto *ch : _channels)
        {
            if (ch)
            {
                uint8_t p = ch->priority();
                if (p > maxPriority)
                {
                    maxPriority = p;
                }
            }
        }

        for (auto *ch : _channels)
        {
            if (ch && ch->priority() == maxPriority)
            {
                ch->begin();
            }
        }
    }

    void ProvisioningManager::stopAllChannels()
    {
        for (auto *ch : _channels)
        {
            if (ch && ch->isActive())
            {
                ch->stop();
            }
        }
    }

} // namespace iotsmartsys::core::provisioning
