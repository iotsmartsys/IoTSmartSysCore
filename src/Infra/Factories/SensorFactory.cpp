#include "Infra/Factories/SensorFactory.h"

#if IOTSMARTSYS_SENSORS_ENABLED
#include "Platform/Arduino/Sensors/DS18B20/DS18B20TemperatureSensor.h"
#include "Platform/Arduino/Sensors/NTC/NtcTemperatureSensor.h"
#include "Platform/Arduino/Sensors/BH1750/Bh1750LuminositySensor.h"
#include "Platform/Arduino/Sensors/WaterLevel/ArduinoUltrassonicWaterLevelSensor.h"
#include "Platform/Arduino/Sensors/GLP/ArduinoGlpSensor.h"
#include "Platform/Arduino/Sensors/HX711/HX711WeightMeter.h"
#endif
#include <memory>

namespace iotsmartsys::infra::factories
{
    using namespace iotsmartsys::core;
#if IOTSMARTSYS_SENSORS_ENABLED
    using namespace iotsmartsys::platform::arduino;
#ifdef DHT_SENSOR_ENABLED
    using iotsmartsys::platform::arduino::DHTSensor;
#endif
#ifdef DS18B20_SENSOR_ENABLED
    using iotsmartsys::platform::arduino::DS18B20TemperatureSensor;
#endif
#endif

    SensorFactory::SensorFactory(ILogger &logger) : _logger(logger)
    {
    }

    std::unique_ptr<core::ITemperatureSensor> SensorFactory::createTemperatureSensor(const int gpio, core::TemperatureSensorModel model)
    {
#if IOTSMARTSYS_SENSORS_ENABLED
        switch (model)
        {
#ifdef DHT_SENSOR_ENABLED
        case core::TemperatureSensorModel::DHT:
            return createDHTSensor(gpio);
#endif
#ifdef DS18B20_SENSOR_ENABLED
        case core::TemperatureSensorModel::DS18B20:
            return std::unique_ptr<core::ITemperatureSensor>(new DS18B20TemperatureSensor(gpio));
#endif
        default:
            return nullptr;
        }
#else
        (void)gpio;
        (void)model;
        return nullptr;
#endif
    }

#if IOTSMARTSYS_SENSORS_ENABLED && defined(DHT_SENSOR_ENABLED)
    std::unique_ptr<iotsmartsys::platform::arduino::DHTSensor> SensorFactory::createDHTSensor(const int gpio, long readIntervalMs)
    {
        return std::unique_ptr<iotsmartsys::platform::arduino::DHTSensor>(new iotsmartsys::platform::arduino::DHTSensor(gpio, readIntervalMs));
    }
#endif

#if IOTSMARTSYS_SENSORS_ENABLED
    std::unique_ptr<iotsmartsys::platform::arduino::NtcTemperatureSensor>
    SensorFactory::createNtcTemperatureSensor(
        const iotsmartsys::platform::arduino::NtcTemperatureSensorConfig &config)
    {
        using iotsmartsys::platform::arduino::NtcTemperatureSensor;
        if (!config.isValid())
        {
            _logger.error("SENSOR_FACTORY", "NTC sensor rejected: invalid configuration.");
            return nullptr;
        }
        if (!NtcTemperatureSensor::isSupportedAdcPin(config.adcPin))
        {
            _logger.error("SENSOR_FACTORY",
                          "NTC sensor rejected: GPIO %d is not a supported ESP32 ADC1 pin.",
                          config.adcPin);
            return nullptr;
        }
        return std::unique_ptr<NtcTemperatureSensor>(new NtcTemperatureSensor(config));
    }
#endif

    std::unique_ptr<core::IDistanceSensor> SensorFactory::createDistanceSensor(const DistanceSensorConfig &cfg)
    {
        const auto &ultrasonicCfg = static_cast<const iotsmartsys::platform::arduino::SensorUltrassonicHCSR04Config &>(cfg);
        return std::unique_ptr<SensorUltrassonicHCSR04>(new SensorUltrassonicHCSR04(ultrasonicCfg));
    }

    std::unique_ptr<iotsmartsys::core::ILuminositySensor> SensorFactory::createLuminositySensor(const int gpioSDA, const int gpioSCL)
    {
#if BH1750_ENABLED
        return std::unique_ptr<Bh1750LuminositySensor>(new Bh1750LuminositySensor(gpioSDA, gpioSCL));
#else
        (void)gpioSDA;
        (void)gpioSCL;
        return nullptr;
#endif
    }

    std::unique_ptr<iotsmartsys::core::IWaterLevelSensor> SensorFactory::createWaterLevelSensor(const int triggerPin, const int echoPin, long minDistance, long maxDistance, WaterLevelRecipentType recipentType)
    {
#if IOTSMARTSYS_SENSORS_ENABLED
        iotsmartsys::platform::arduino::SensorUltrassonicHCSR04Config ultrasonicCfg;
        ultrasonicCfg.triggerPin = triggerPin;
        ultrasonicCfg.echoPin = echoPin;
        ultrasonicCfg.minDistance = minDistance;
        ultrasonicCfg.maxDistance = maxDistance;
        return std::unique_ptr<ArduinoUltrassonicWaterLevelSensor>(new ArduinoUltrassonicWaterLevelSensor(new SensorUltrassonicHCSR04(ultrasonicCfg), recipentType));
#else
        (void)triggerPin;
        (void)echoPin;
        (void)minDistance;
        (void)maxDistance;
        (void)recipentType;
        return nullptr;
#endif
    }

    std::unique_ptr<core::IGlpSensor> SensorFactory::createGlpSensor(int pinAO, int pinDO)
    {
#if IOTSMARTSYS_SENSORS_ENABLED
        return std::unique_ptr<ArduinoGlpSensor>(new ArduinoGlpSensor(pinAO, pinDO, _logger));
#else
        (void)pinAO;
        (void)pinDO;
        return nullptr;
#endif
    }

    std::unique_ptr<core::IGlpMeter> SensorFactory::createGlpMeter(const core::GlpMeterCreationConfig &cfg)
    {
#if IOTSMARTSYS_SENSORS_ENABLED
        HX711WeightMeter::Config hxCfg;
        hxCfg.doutPin = cfg.doutPin;
        hxCfg.sckPin = cfg.sckPin;
        hxCfg.tare = cfg.tare;
        hxCfg.variationTolerance = cfg.variationTolerance;
        hxCfg.readOfTimesIntervalMs = cfg.readOfTimesIntervalMs;
        hxCfg.readType = (cfg.readType == core::GlpMeterReadType::INTERVAL)
                             ? HX711WeightMeter::ReadType::INTERVAL
                             : HX711WeightMeter::ReadType::CONTINUOUS;

        return std::unique_ptr<HX711WeightMeter>(new HX711WeightMeter(hxCfg));
#else
        (void)cfg;
        return nullptr;
#endif
    }

    std::unique_ptr<core::IIRCommandSensor> SensorFactory::createIRCommandSensor(int pin)
    {
#if defined(IR_REMOTE_ESP8266_ENABLED) && IR_REMOTE_ESP8266_ENABLED == 1
        return std::unique_ptr<core::IIRCommandSensor>(new iotsmartsys::platform::arduino::ArduinoIRCommandSensor(pin));
#else
        (void)pin;
        return nullptr;
#endif
    }

} // namespace iotsmartsys::infra::factories
