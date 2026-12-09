#include "INA228PowerSensor.h"

#include <Arduino.h>
#include <cmath>

#include "Contracts/Logging/Log.h"

namespace iotsmartsys::platform::arduino
{
    namespace
    {
        constexpr const char *kLogTag = "INA228_POWER";
    }

    INA228PowerSensor::INA228PowerSensor(
        INA228Device &device, const INA228PowerSensorConfig &config)
        : _device(device), _config(config)
    {
    }

    void INA228PowerSensor::setup()
    {
        _measurement = {};
        _lastAttemptMs = 0;
        _lastStateReadMs = 0;
        _hasAttemptedReading = false;
        _setupComplete = false;

        if (!configValid())
        {
            iotsmartsys::core::Log::get().error(kLogTag, "Invalid power sensor configuration.");
            return;
        }
        _setupComplete = _device.setup();
    }

    void INA228PowerSensor::handle()
    {
        if (!_setupComplete)
        {
            return;
        }

        const std::uint32_t nowMs = millis();
        if (_hasAttemptedReading &&
            static_cast<std::uint32_t>(nowMs - _lastAttemptMs) < _config.readingIntervalMs)
        {
            return;
        }

        _hasAttemptedReading = true;
        _lastAttemptMs = nowMs;

        float voltageV = 0.0f;
        float shuntV = 0.0f;
        bool saturated = false;
        auto result = _device.readBusVoltage(voltageV);
        if (result == INA228Device::ReadResult::Complete)
        {
            result = _device.readShuntVoltage(shuntV, saturated);
        }
        if (result == INA228Device::ReadResult::Pending)
        {
            return;
        }

        const float currentA = _config.polarity * (shuntV / _config.shuntResistanceOhms);
        if (result == INA228Device::ReadResult::Failed ||
            !std::isfinite(voltageV) || !std::isfinite(currentA))
        {
            invalidate(iotsmartsys::core::PowerMeasurementStatus::NOT_READY);
            iotsmartsys::core::Log::get().error(kLogTag, "INA228 power acquisition failed.");
            return;
        }

        _lastStateReadMs = millis();
        const float magnitudeA = std::fabs(currentA);
        if (saturated || voltageV < _config.minimumVoltageV ||
            voltageV >= _config.maximumVoltageV || magnitudeA > _config.maximumAbsoluteCurrentA)
        {
            invalidate(iotsmartsys::core::PowerMeasurementStatus::INPUT_INVALID);
            return;
        }

        const double qualifiedCurrentA = magnitudeA < _config.deadbandA ? 0.0 : magnitudeA;
        _measurement.powerW = static_cast<double>(voltageV) * qualifiedCurrentA;
        _measurement.measurementStatus = iotsmartsys::core::PowerMeasurementStatus::ESTIMATED;
    }

    long INA228PowerSensor::lastStateReadMillis() const
    {
        return static_cast<long>(_lastStateReadMs);
    }

    const iotsmartsys::core::PowerMeasurement &INA228PowerSensor::powerMeasurement() const
    {
        return _measurement;
    }

    bool INA228PowerSensor::configValid() const
    {
        if (_config.readingIntervalMs == 0 ||
            !std::isfinite(_config.shuntResistanceOhms) || _config.shuntResistanceOhms <= 0.0f ||
            (_config.polarity != 1.0f && _config.polarity != -1.0f) ||
            !std::isfinite(_config.deadbandA) || _config.deadbandA < 0.0f ||
            !std::isfinite(_config.minimumReportableA) || _config.minimumReportableA < _config.deadbandA ||
            !std::isfinite(_config.maximumAbsoluteCurrentA) || _config.maximumAbsoluteCurrentA <= 0.0f ||
            _config.minimumReportableA > _config.maximumAbsoluteCurrentA ||
            !std::isfinite(_config.minimumVoltageV) || _config.minimumVoltageV < 0.0f ||
            !std::isfinite(_config.maximumVoltageV) ||
            _config.maximumVoltageV <= _config.minimumVoltageV || _config.maximumVoltageV > 85.0f)
        {
            return false;
        }

        const float maximumMeasurableCurrentA = _device.shuntFullScaleV() / _config.shuntResistanceOhms;
        return std::isfinite(maximumMeasurableCurrentA) &&
               _config.maximumAbsoluteCurrentA <= maximumMeasurableCurrentA;
    }

    void INA228PowerSensor::invalidate(iotsmartsys::core::PowerMeasurementStatus status)
    {
        _measurement.powerW.reset();
        _measurement.measurementStatus = status;
    }
}
