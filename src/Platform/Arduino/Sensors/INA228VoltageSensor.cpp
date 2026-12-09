#include "Platform/Arduino/Sensors/INA228VoltageSensor.h"

#include <Arduino.h>
#include <cmath>

#include "Contracts/Logging/Log.h"

namespace iotsmartsys::platform::arduino
{
    namespace
    {
        constexpr const char *kLogTag = "INA228_VOLTAGE";

        bool elapsed(std::uint32_t now, std::uint32_t since, std::uint32_t interval)
        {
            return static_cast<std::uint32_t>(now - since) >= interval;
        }
    }

    INA228VoltageSensor::INA228VoltageSensor(
        INA228Device &device, const INA228VoltageSensorConfig &config)
        : _device(device), _config(config)
    {
    }

    void INA228VoltageSensor::setup()
    {
        _measurement = {};
        _lastStateReadMs = 0;
        _lastAttemptMs = 0;
        _hasAttemptedReading = false;
        _setupComplete = false;

        if (!configValid())
        {
            core::Log::get().error(kLogTag, "Invalid INA228 voltage sensor configuration.");
            return;
        }
        _setupComplete = _device.setup();
    }

    void INA228VoltageSensor::handle()
    {
        if (!_setupComplete)
        {
            return;
        }

        const std::uint32_t nowMs = millis();
        if (_hasAttemptedReading &&
            !elapsed(nowMs, _lastAttemptMs, _config.readingIntervalMs))
        {
            return;
        }

        _lastAttemptMs = nowMs;
        _hasAttemptedReading = true;
        float voltageV = 0.0f;
        const auto result = _device.readBusVoltage(voltageV);
        if (result == INA228Device::ReadResult::Pending)
        {
            return;
        }

        if (result == INA228Device::ReadResult::Failed || !std::isfinite(voltageV))
        {
            _measurement = {};
            core::Log::get().error(kLogTag, "INA228 voltage acquisition failed.");
            return;
        }

        if (voltageV < _config.minimumVoltageV)
        {
            _measurement.voltageV = -1000.0f;
            _measurement.measurementStatus = iotsmartsys::core::VoltageMeasurementStatus::BELOW_MINIMUM;
        }
        else if (voltageV >= _config.maximumVoltageV)
        {
            _measurement.voltageV.reset();
            _measurement.measurementStatus = iotsmartsys::core::VoltageMeasurementStatus::ADC_SATURATION;
        }
        else
        {
            _measurement.voltageV = voltageV;
            _measurement.measurementStatus = iotsmartsys::core::VoltageMeasurementStatus::VALID;
        }

        _lastStateReadMs = millis();
    }

    long INA228VoltageSensor::lastStateReadMillis() const
    {
        return static_cast<long>(_lastStateReadMs);
    }

    const iotsmartsys::core::VoltageMeasurement &INA228VoltageSensor::voltageMeasurement() const
    {
        return _measurement;
    }

    bool INA228VoltageSensor::configValid() const
    {
        return _config.readingIntervalMs > 0 &&
               std::isfinite(_config.minimumVoltageV) && _config.minimumVoltageV >= 0.0f &&
               std::isfinite(_config.maximumVoltageV) &&
               _config.maximumVoltageV > _config.minimumVoltageV &&
               _config.maximumVoltageV <= 85.0f;
    }
}
