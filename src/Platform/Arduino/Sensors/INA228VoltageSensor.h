#pragma once

#include <cstdint>

#include "Contracts/Sensors/IVoltageSensor.h"
#include "Platform/Arduino/Sensors/INA228Device.h"

namespace iotsmartsys::platform::arduino
{
    struct INA228VoltageSensorConfig
    {
        float minimumVoltageV{0.0f};
        float maximumVoltageV{0.0f};
        std::uint32_t readingIntervalMs{500};
    };

    class INA228VoltageSensor final : public iotsmartsys::core::IVoltageSensor
    {
    public:
        INA228VoltageSensor(INA228Device &device, const INA228VoltageSensorConfig &config);

        void setup() override;
        void handle() override;
        long lastStateReadMillis() const override;
        const iotsmartsys::core::VoltageMeasurement &voltageMeasurement() const override;

    private:
        bool configValid() const;

        INA228Device &_device;
        INA228VoltageSensorConfig _config;
        iotsmartsys::core::VoltageMeasurement _measurement;
        std::uint32_t _lastAttemptMs{0};
        std::uint32_t _lastStateReadMs{0};
        bool _setupComplete{false};
        bool _hasAttemptedReading{false};
    };
}
