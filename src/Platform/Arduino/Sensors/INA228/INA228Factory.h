#pragma once
#include <Wire.h>
#include "INA228CurrentSensor.h"
#include "INA228PowerSensor.h"
#include "INA228VoltageSensor.h"

namespace iotsmartsys::platform::arduino::ina228
{

    static INA228DeviceConfig buildDeviceConfig()
    {
        INA228DeviceConfig config;
        config.shuntRange = INA228ShuntRange::MV_40_96;
        return config;
    }

    static INA228VoltageSensorConfig buildVoltageConfig()
    {
        INA228VoltageSensorConfig config;
        config.maximumVoltageV = 6.0f;
        return config;
    }

    static INA228CurrentSensorConfig buildCurrentConfig()
    {
        INA228CurrentSensorConfig config;
        config.shuntResistanceOhms = 0.015f;
        config.deadbandA = 0.005f;
        config.minimumReportableA = 0.010f;
        config.maximumAbsoluteCurrentA = 0.500f;
        return config;
    }

    static INA228PowerSensorConfig buildPowerConfig(
        const INA228VoltageSensorConfig &voltage, const INA228CurrentSensorConfig &current)
    {
        INA228PowerSensorConfig config;
        config.minimumVoltageV = voltage.minimumVoltageV;
        config.maximumVoltageV = voltage.maximumVoltageV;
        config.shuntResistanceOhms = current.shuntResistanceOhms;
        config.polarity = current.polarity;
        config.deadbandA = current.deadbandA;
        config.minimumReportableA = current.minimumReportableA;
        config.maximumAbsoluteCurrentA = current.maximumAbsoluteCurrentA;
        config.readingIntervalMs = 5000;
        return config;
    }

    // Construction order preserves the external ownership chain: the device
    // and adapters outlive the SmartSysApp capabilities that reference them.
    static INA228DeviceConfig deviceConfig = buildDeviceConfig();
    static INA228Device device(Wire, deviceConfig);
    static INA228VoltageSensorConfig voltageConfig = buildVoltageConfig();
    static INA228VoltageSensor voltageAdapter(device, voltageConfig);
    static INA228CurrentSensorConfig currentConfig = buildCurrentConfig();
    static INA228CurrentSensor currentAdapter(device, currentConfig);
    static INA228PowerSensorConfig powerConfig = buildPowerConfig(voltageConfig, currentConfig);
    static INA228PowerSensor powerAdapter(device, powerConfig);

} // namespace iotsmartsys::platform::arduino::ina228
