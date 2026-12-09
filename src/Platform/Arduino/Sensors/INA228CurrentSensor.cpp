#include "Platform/Arduino/Sensors/INA228CurrentSensor.h"

#include <Arduino.h>
#include <cmath>

#include "Contracts/Logging/Log.h"

namespace iotsmartsys::platform::arduino
{
    namespace
    {
        constexpr const char *kLogTag = "INA228_CURRENT";

        bool elapsed(std::uint32_t now, std::uint32_t since, std::uint32_t interval)
        {
            return static_cast<std::uint32_t>(now - since) >= interval;
        }
    }

    INA228CurrentSensor::INA228CurrentSensor(
        INA228Device &device, const INA228CurrentSensorConfig &config)
        : _device(device), _config(config)
    {
    }

    void INA228CurrentSensor::setup()
    {
        _measurement = {};
        _lastStateReadMs = 0;
        _lastAttemptMs = 0;
        _hasAttemptedReading = false;
        _setupComplete = false;

        if (!configValid())
        {
            core::Log::get().error(kLogTag, "Invalid INA228 current sensor configuration.");
            return;
        }
        _setupComplete = _device.setup();
    }

    void INA228CurrentSensor::handle()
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
        float shuntV = 0.0f;
        bool saturated = false;
        const auto result = _device.readShuntVoltage(shuntV, saturated);
        if (result == INA228Device::ReadResult::Pending)
        {
            return;
        }

        const float currentA = _config.polarity * (shuntV / _config.shuntResistanceOhms);

        if (result == INA228Device::ReadResult::Failed || !std::isfinite(currentA))
        {
            _measurement = {};
            core::Log::get().error(kLogTag, "INA228 current acquisition failed.");
            return;
        }

        const float magnitudeA = std::fabs(currentA);
        if (saturated || magnitudeA > _config.maximumAbsoluteCurrentA)
        {
            _measurement.currentA.reset();
            _measurement.measurementStatus =
                iotsmartsys::core::CurrentMeasurementStatus::OVERCURRENT_OR_SATURATION;
        }
        else if (magnitudeA < _config.deadbandA)
        {
            _measurement.currentA = 0.0f;
            _measurement.measurementStatus = iotsmartsys::core::CurrentMeasurementStatus::ESTIMATED;
        }
        else if (magnitudeA < _config.minimumReportableA)
        {
            _measurement.currentA = currentA;
            _measurement.measurementStatus = iotsmartsys::core::CurrentMeasurementStatus::ESTIMATED;
        }
        else
        {
            _measurement.currentA = currentA;
            _measurement.measurementStatus = iotsmartsys::core::CurrentMeasurementStatus::VALID;
        }

        _lastStateReadMs = millis();
    }

    long INA228CurrentSensor::lastStateReadMillis() const
    {
        return static_cast<long>(_lastStateReadMs);
    }

    const iotsmartsys::core::CurrentMeasurement &INA228CurrentSensor::currentMeasurement() const
    {
        return _measurement;
    }

    std::optional<float> INA228CurrentSensor::calibratedZeroAdcMv() const
    {
        return std::nullopt;
    }

    void INA228CurrentSensor::requestZeroCalibration()
    {
        iotsmartsys::core::Log::get().warn(
            kLogTag, "Zero calibration is not applicable to INA228 shunt measurements.");
    }

    bool INA228CurrentSensor::configValid() const
    {
        if (_config.readingIntervalMs == 0 ||
            !std::isfinite(_config.shuntResistanceOhms) || _config.shuntResistanceOhms <= 0.0f ||
            (_config.polarity != 1.0f && _config.polarity != -1.0f) ||
            !std::isfinite(_config.deadbandA) || _config.deadbandA < 0.0f ||
            !std::isfinite(_config.minimumReportableA) || _config.minimumReportableA < 0.0f ||
            !std::isfinite(_config.maximumAbsoluteCurrentA) ||
            _config.maximumAbsoluteCurrentA <= 0.0f)
        {
            return false;
        }

        const float maximumMeasurableCurrentA = _device.shuntFullScaleV() / _config.shuntResistanceOhms;
        return std::isfinite(maximumMeasurableCurrentA) &&
               _config.maximumAbsoluteCurrentA <= maximumMeasurableCurrentA &&
               _config.deadbandA <= _config.minimumReportableA &&
               _config.minimumReportableA <= _config.maximumAbsoluteCurrentA;
    }
}
