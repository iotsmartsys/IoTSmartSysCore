#pragma once

#include <cstdint>

class TwoWire;

namespace iotsmartsys::platform::arduino
{
    enum class INA228Averaging : std::uint8_t
    {
        SAMPLES_1,
        SAMPLES_4,
        SAMPLES_16,
        SAMPLES_64,
        SAMPLES_128,
        SAMPLES_256,
        SAMPLES_512,
        SAMPLES_1024
    };

    enum class INA228ConversionTime : std::uint8_t
    {
        US_50,
        US_84,
        US_150,
        US_280,
        US_540,
        US_1052,
        US_2074,
        US_4120
    };

    enum class INA228ShuntRange : std::uint8_t
    {
        MV_163_84,
        MV_40_96
    };

    struct INA228DeviceConfig
    {
        std::uint8_t i2cAddress{0x40};
        INA228Averaging averaging{INA228Averaging::SAMPLES_16};
        INA228ConversionTime busConversionTime{INA228ConversionTime::US_1052};
        INA228ConversionTime shuntConversionTime{INA228ConversionTime::US_1052};
        INA228ShuntRange shuntRange{INA228ShuntRange::MV_163_84};
    };

    class INA228Device final
    {
    public:
        // The application must initialize the borrowed bus before setup().
        explicit INA228Device(TwoWire &wire, const INA228DeviceConfig &config = {});
        INA228Device(const INA228Device &) = delete;
        INA228Device &operator=(const INA228Device &) = delete;

        bool setup();
        float shuntFullScaleV() const;

        float busVoltage() const;
        float currentAmps() const;

    private:
        friend class INA228VoltageSensor;
        friend class INA228CurrentSensor;

        enum class ReadResult { Pending, Failed, Complete };

        ReadResult readBusVoltage(float &voltageV);
        ReadResult readShuntVoltage(float &voltageV, bool &saturated);
        ReadResult readConversion(std::uint8_t reg, std::uint32_t &code);

        TwoWire &_wire;
        INA228DeviceConfig _config;
        bool _setupAttempted{false};
        bool _available{false};
        bool _firstConversionComplete{false};
    };
}
