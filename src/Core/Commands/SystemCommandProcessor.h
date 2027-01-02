#pragma once

#include <atomic>
#include <cstdint>
#include <functional>
#include "Contracts/Commands/ICommandProcessor.h"
#include "Contracts/Logging/ILogger.h"

namespace iotsmartsys::core
{
    class SystemCommandProcessor : public ICommandProcessor
    {
    public:
        using PublishAcceptance = std::function<int(const DeviceCommand &)>;
        using AcceptanceDelivered = std::function<bool(int)>;

        SystemCommandProcessor(ILogger &logger, PublishAcceptance publish = {},
                               AcceptanceDelivered delivered = {});
        bool handleProvisioningRestart();

        bool process(const DeviceCommand &command) override;
        void restartSafely();
        static bool consumeProvisioningRequest();
        
        private:
        ILogger &_logger;
        PublishAcceptance _publishAcceptance;
        AcceptanceDelivered _acceptanceDelivered;
        std::atomic_flag _provisioningRequested = ATOMIC_FLAG_INIT;
        std::atomic<bool> _provisioningRestartPending{false};
        int _acceptancePacketId{-1};
        uint32_t _acceptanceStartedAtMs{0};
        void reset_all_gpio_safely();
        void full_soft_powercycle_restart();
    };
}