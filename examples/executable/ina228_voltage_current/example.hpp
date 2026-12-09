#pragma once

#include <Arduino.h>
#include <Wire.h>

#include "SmartSysApp.h"

#ifndef ESP32_SDA
#error "ina228_voltage_current requires the official ESP32_SDA symbol"
#endif

#ifndef ESP32_SCL
#error "ina228_voltage_current requires the official ESP32_SCL symbol"
#endif

#ifndef EXAMPLE_BOARD_ID
#error "ina228_voltage_current requires EXAMPLE_BOARD_ID"
#endif

#ifndef EXAMPLE_INA228_VOLTAGE_ID
#error "ina228_voltage_current requires EXAMPLE_INA228_VOLTAGE_ID"
#endif

#ifndef EXAMPLE_INA228_CURRENT_ID
#error "ina228_voltage_current requires EXAMPLE_INA228_CURRENT_ID"
#endif

#ifndef EXAMPLE_INA228_LOG_INTERVAL_MS
#error "ina228_voltage_current requires EXAMPLE_INA228_LOG_INTERVAL_MS"
#endif

#if EXAMPLE_INA228_LOG_INTERVAL_MS < 1000
#error "ina228_voltage_current reporting interval must be at least 1000 ms"
#endif

namespace executable_example
{
    using iotsmartsys::core::CurrentMeasurement;
    using iotsmartsys::core::CurrentSensorCapability;
    using iotsmartsys::core::VoltageMeasurement;
    using iotsmartsys::core::VoltageSensorCapability;
    using iotsmartsys::platform::arduino::INA228ShuntRange;
    using iotsmartsys::platform::arduino::INA228CurrentSensor;
    using iotsmartsys::platform::arduino::INA228CurrentSensorConfig;
    using iotsmartsys::platform::arduino::INA228Device;
    using iotsmartsys::platform::arduino::INA228DeviceConfig;
    using iotsmartsys::platform::arduino::INA228VoltageSensor;
    using iotsmartsys::platform::arduino::INA228VoltageSensorConfig;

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

    // Construction order preserves the external ownership chain: the device
    // and adapters outlive SmartSysApp and both capabilities that reference them.
    static INA228DeviceConfig deviceConfig = buildDeviceConfig();
    static INA228Device device(Wire, deviceConfig);
    static INA228VoltageSensorConfig voltageConfig = buildVoltageConfig();
    static INA228VoltageSensor voltageAdapter(device, voltageConfig);
    static INA228CurrentSensorConfig currentConfig = buildCurrentConfig();
    static INA228CurrentSensor currentAdapter(device, currentConfig);
    static iotsmartsys::SmartSysApp app;
    static VoltageSensorCapability *voltageCapability = nullptr;
    static CurrentSensorCapability *currentCapability = nullptr;
    static unsigned long lastReportMs = 0;
    static bool busReady = false;

    static void reportVoltage()
    {
        if (voltageCapability == nullptr)
        {
            Serial.println("[example] voltage capability unavailable");
            return;
        }

        const VoltageMeasurement &measurement = voltageCapability->voltageMeasurement();
        if (measurement.voltageV.has_value())
        {
            Serial.printf("[example] voltage=%.2f V measurementStatus=%s\n",
                          static_cast<double>(measurement.voltageV.value()),
                          iotsmartsys::core::toString(measurement.measurementStatus));
        }
        else
        {
            Serial.printf("[example] voltage=<none> measurementStatus=%s\n",
                          iotsmartsys::core::toString(measurement.measurementStatus));
        }
    }

    static void reportCurrent()
    {
        if (currentCapability == nullptr)
        {
            Serial.println("[example] current capability unavailable");
            return;
        }

        const CurrentMeasurement &measurement = currentCapability->currentMeasurement();
        if (measurement.currentA.has_value())
        {
            Serial.printf("[example] current=%.3f A measurementStatus=%s supplyStatus=%s\n",
                          static_cast<double>(measurement.currentA.value()),
                          iotsmartsys::core::toString(measurement.measurementStatus),
                          iotsmartsys::core::toString(measurement.supplyStatus));
        }
        else
        {
            Serial.printf("[example] current=<none> measurementStatus=%s supplyStatus=%s\n",
                          iotsmartsys::core::toString(measurement.measurementStatus),
                          iotsmartsys::core::toString(measurement.supplyStatus));
        }
    }
}

void setup()
{
    Serial.begin(115200);
    if (!Wire.begin(ESP32_SDA, ESP32_SCL))
    {
        Serial.println("[example] Wire initialization failed");
        return;
    }
    executable_example::busReady = true;

    Serial.printf(
        "[example] id=ina228_voltage_current board=%s bus=Wire "
        "sda_symbol=ESP32_SDA sda_gpio=%d scl_symbol=ESP32_SCL scl_gpio=%d "
        "address=0x%02X shunt_ohms=%.3f adc_range=40.96mV averaging=16 "
        "bus_conversion=1052us shunt_conversion=1052us voltage_capability=%s "
        "current_capability=%s adapter_interval_ms=%lu capability_interval_ms=1000\n",
        EXAMPLE_BOARD_ID,
        ESP32_SDA,
        ESP32_SCL,
        static_cast<unsigned>(executable_example::deviceConfig.i2cAddress),
        static_cast<double>(executable_example::currentConfig.shuntResistanceOhms),
        EXAMPLE_INA228_VOLTAGE_ID,
        EXAMPLE_INA228_CURRENT_ID,
        static_cast<unsigned long>(executable_example::voltageConfig.readingIntervalMs));

    executable_example::voltageCapability = executable_example::app.addVoltageSensor(
        EXAMPLE_INA228_VOLTAGE_ID, executable_example::voltageAdapter, 1000);
    if (executable_example::voltageCapability == nullptr)
    {
        Serial.println("[example] voltage registration failed; see runtime log");
    }

    executable_example::currentCapability = executable_example::app.addCurrentSensor(
        EXAMPLE_INA228_CURRENT_ID, executable_example::currentAdapter, 1000);
    if (executable_example::currentCapability == nullptr)
    {
        Serial.println("[example] current registration failed; see runtime log");
    }

    executable_example::app.setup();
}

void loop()
{
    if (!executable_example::busReady)
    {
        return;
    }
    executable_example::app.handle();

    const unsigned long nowMs = millis();
    if (nowMs - executable_example::lastReportMs < EXAMPLE_INA228_LOG_INTERVAL_MS)
    {
        return;
    }

    executable_example::lastReportMs = nowMs;
    executable_example::reportVoltage();
    executable_example::reportCurrent();
}
