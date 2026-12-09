#pragma once

#include <cstdint>

#include "Contracts/Sensors/IPowerSensor.h"
#include "INA228Device.h"

namespace iotsmartsys::platform::arduino
{
    struct INA228PowerSensorConfig
    {
        float shuntResistanceOhms{0.0f};
        float polarity{1.0f};
        float deadbandA{0.0f};
        float minimumReportableA{0.0f};
        float maximumAbsoluteCurrentA{0.0f};
        float minimumVoltageV{0.0f};
        float maximumVoltageV{0.0f};
        std::uint32_t readingIntervalMs{500};
    };

    class INA228PowerSensor final : public iotsmartsys::core::IPowerSensor
    {
    public:
        INA228PowerSensor(INA228Device &device, const INA228PowerSensorConfig &config);

        void setup() override;
        void handle() override;
        long lastStateReadMillis() const override;
        const iotsmartsys::core::PowerMeasurement &powerMeasurement() const override;

    private:
        bool configValid() const;
        void invalidate(iotsmartsys::core::PowerMeasurementStatus status);

        INA228Device &_device;
        INA228PowerSensorConfig _config;
        iotsmartsys::core::PowerMeasurement _measurement;
        std::uint32_t _lastAttemptMs{0};
        std::uint32_t _lastStateReadMs{0};
        bool _setupComplete{false};
        bool _hasAttemptedReading{false};
    };
}
