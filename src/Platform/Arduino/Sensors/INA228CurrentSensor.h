#pragma once

#include <cstdint>
#include <optional>

#include "Contracts/Sensors/ICurrentSensor.h"
#include "Platform/Arduino/Sensors/INA228Device.h"

namespace iotsmartsys::platform::arduino
{
    struct INA228CurrentSensorConfig
    {
        float shuntResistanceOhms{0.0f};
        float polarity{1.0f};
        float deadbandA{0.0f};
        float minimumReportableA{0.0f};
        float maximumAbsoluteCurrentA{0.0f};
        std::uint32_t readingIntervalMs{500};
    };

    class INA228CurrentSensor final : public iotsmartsys::core::ICurrentSensor
    {
    public:
        INA228CurrentSensor(INA228Device &device, const INA228CurrentSensorConfig &config);

        void setup() override;
        void handle() override;
        long lastStateReadMillis() const override;
        const iotsmartsys::core::CurrentMeasurement &currentMeasurement() const override;
        std::optional<float> calibratedZeroAdcMv() const override;
        void requestZeroCalibration() override;

    private:
        bool configValid() const;

        INA228Device &_device;
        INA228CurrentSensorConfig _config;
        iotsmartsys::core::CurrentMeasurement _measurement;
        std::uint32_t _lastAttemptMs{0};
        std::uint32_t _lastStateReadMs{0};
        bool _setupComplete{false};
        bool _hasAttemptedReading{false};
    };
}
