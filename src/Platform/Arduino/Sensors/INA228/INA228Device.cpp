#include "INA228Device.h"

#include <Adafruit_I2CRegister.h>

#include "Contracts/Logging/Log.h"

namespace iotsmartsys::platform::arduino
{
    namespace
    {
        constexpr const char *kLogTag = "INA228_DEVICE";
        // INA228 register map, TI datasheet SLYS021A, section 7.6.
        constexpr std::uint8_t kConfigReg = 0x00;
        constexpr std::uint8_t kAdcConfigReg = 0x01;
        constexpr std::uint8_t kShuntVoltageReg = 0x04;
        constexpr std::uint8_t kBusVoltageReg = 0x05;
        constexpr std::uint8_t kDiagnosticReg = 0x0B;
        constexpr std::uint8_t kManufacturerReg = 0x3E;
        constexpr std::uint8_t kDeviceIdReg = 0x3F;
        constexpr std::uint16_t kBusAndShuntContinuous = 0xBu << 12;
        constexpr std::uint16_t kINA228DeviceId = 0x228;
        constexpr std::uint16_t kTiManufacturerId = 0x5449;
        constexpr std::uint16_t kConversionReady = 1u << 1;
        constexpr std::uint16_t kNarrowShuntRange = 1u << 4;
        constexpr std::uint32_t kSignBit = 1u << 19;
        constexpr std::int32_t kShuntCodeMin = -524288;
        constexpr std::int32_t kShuntCodeMax = 524287;

        bool readWord(Adafruit_I2CDevice &device, std::uint8_t reg, std::uint16_t &value)
        {
            Adafruit_I2CRegister regWord(&device, reg, 2, MSBFIRST);
            return regWord.read(&value);
        }

        bool writeVerified(Adafruit_I2CDevice &device, std::uint8_t reg, std::uint16_t value)
        {
            Adafruit_I2CRegister regWord(&device, reg, 2, MSBFIRST);
            std::uint16_t actual = 0;
            return regWord.write(value) && regWord.read(&actual) && actual == value;
        }
    }

    INA228Device::INA228Device(TwoWire &wire, const INA228DeviceConfig &config)
        : _wire(wire), _config(config)
    {
    }

    bool INA228Device::setup()
    {
        if (_setupAttempted)
        {
            return _available;
        }
        _setupAttempted = true;

        const auto average = static_cast<std::uint8_t>(_config.averaging);
        const auto busTime = static_cast<std::uint8_t>(_config.busConversionTime);
        const auto shuntTime = static_cast<std::uint8_t>(_config.shuntConversionTime);
        if (_config.i2cAddress < 0x40 || _config.i2cAddress > 0x4F ||
            average > 7 || busTime > 7 || shuntTime > 7 ||
            (_config.shuntRange != INA228ShuntRange::MV_163_84 &&
             _config.shuntRange != INA228ShuntRange::MV_40_96))
        {
            core::Log::get().error(kLogTag, "Invalid INA228 device configuration.");
            return false;
        }

        // BusIO register operations preserve the transport status. The scalar
        // Adafruit INA228 getters cannot distinguish a read failure from data.
        Adafruit_I2CDevice device(_config.i2cAddress, &_wire);
        std::uint16_t manufacturer = 0;
        std::uint16_t deviceId = 0;
        if (!readWord(device, kManufacturerReg, manufacturer) ||
            !readWord(device, kDeviceIdReg, deviceId))
        {
            core::Log::get().error(kLogTag, "I2C error reading INA228 device identification.");
            return false;
        }
        if (manufacturer != kTiManufacturerId || (deviceId >> 4) != kINA228DeviceId)
        {
            core::Log::get().error(kLogTag, "Unexpected chip identification at INA228 address.");
            return false;
        }

        // The final ADC_CONFIG write restarts conversion and clears CNVRF.
        const std::uint16_t config =
            _config.shuntRange == INA228ShuntRange::MV_40_96 ? kNarrowShuntRange : 0;
        const std::uint16_t adcConfig =
            kBusAndShuntContinuous | (busTime << 9) | (shuntTime << 6) | average;
        _available = writeVerified(device, kConfigReg, config) &&
                     writeVerified(device, kAdcConfigReg, adcConfig);
        if (!_available)
        {
            core::Log::get().error(kLogTag, "Could not write and verify INA228 conversion configuration.");
        }
        return _available;
    }

    float INA228Device::shuntFullScaleV() const
    {
        return _config.shuntRange == INA228ShuntRange::MV_40_96 ? 0.04096f : 0.16384f;
    }

    INA228Device::ReadResult INA228Device::readConversion(std::uint8_t reg, std::uint32_t &code)
    {
        if (!_available)
        {
            return ReadResult::Failed;
        }

        Adafruit_I2CDevice device(_config.i2cAddress, &_wire);
        if (!_firstConversionComplete)
        {
            std::uint16_t diagnostic = 0;
            if (!readWord(device, kDiagnosticReg, diagnostic))
            {
                return ReadResult::Failed;
            }
            if ((diagnostic & kConversionReady) == 0)
            {
                return ReadResult::Pending;
            }
            // Reading DIAG_ALRT can clear the flag. Keep readiness for both adapters.
            _firstConversionComplete = true;
        }

        Adafruit_I2CRegister reading(&device, reg, 3, MSBFIRST);
        std::uint8_t bytes[3]{};
        if (!reading.read(bytes, sizeof(bytes)))
        {
            return ReadResult::Failed;
        }
        code = (static_cast<std::uint32_t>(bytes[0]) << 12) |
               (static_cast<std::uint32_t>(bytes[1]) << 4) |
               (bytes[2] >> 4);
        return ReadResult::Complete;
    }

    INA228Device::ReadResult INA228Device::readBusVoltage(float &voltageV)
    {
        std::uint32_t code = 0;
        const auto result = readConversion(kBusVoltageReg, code);
        if (result == ReadResult::Complete)
        {
            voltageV = static_cast<float>(code) * 195.3125e-6f;
        }
        return result;
    }

    INA228Device::ReadResult INA228Device::readShuntVoltage(float &voltageV, bool &saturated)
    {
        std::uint32_t code = 0;
        const auto result = readConversion(kShuntVoltageReg, code);
        if (result == ReadResult::Complete)
        {
            const auto signedCode = static_cast<std::int32_t>(code) -
                                    ((code & kSignBit) != 0 ? 2 * static_cast<std::int32_t>(kSignBit) : 0);
            voltageV = static_cast<float>(signedCode) * (shuntFullScaleV() / kSignBit);
            saturated = signedCode == kShuntCodeMin || signedCode == kShuntCodeMax;
        }
        return result;
    }

    float INA228Device::busVoltage() const
    {
        float voltageV = 0.0f;
        const auto result = readBusVoltage(voltageV);
        return result == ReadResult::Complete ? voltageV : 0.0f;
    }

    float INA228Device::currentAmps() const
    {
        float voltageV = 0.0f;
        bool saturated = false;
        const auto result = readShuntVoltage(voltageV, saturated);
        return result == ReadResult::Complete ? voltageV / shuntFullScaleV() : 0.0f;
    }
}
