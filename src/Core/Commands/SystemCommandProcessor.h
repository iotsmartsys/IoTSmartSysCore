#pragma once

#include <atomic>
#include "Contracts/Commands/ICommandProcessor.h"
#include "Contracts/Logging/ILogger.h"

namespace iotsmartsys::core
{
    class SystemCommandProcessor : public ICommandProcessor
    {
    public:
        SystemCommandProcessor(ILogger &logger);

        bool process(const DeviceCommand &command) override;
        void restartSafely();
        static bool consumeProvisioningRequest();
        
        private:
        ILogger &_logger;
        std::atomic_flag _provisioningRequested = ATOMIC_FLAG_INIT;
        void reset_all_gpio_safely();
        void full_soft_powercycle_restart();
    };
}