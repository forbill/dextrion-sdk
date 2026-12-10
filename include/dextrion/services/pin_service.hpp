#pragma once
#include "dextrion/core/result.hpp"
namespace dextrion {
enum class PinFunction : unsigned char { GpioInput, GpioOutput, Uart, I2c, Spi, Pwm, Twai, I2s, Peripheral };
enum class PeripheralSignal : unsigned char {
 UartTx,UartRx,UartRts,UartCts,I2cSda,I2cScl,SpiMosi,SpiMiso,SpiClock,SpiChipSelect,
 Pwm,TwaiTx,TwaiRx,I2sDataOut,I2sDataIn,I2sBitClock,I2sWordSelect
};
class IPinService {
public:
 virtual ~IPinService()=default;
 virtual Status claim(int gpio,PinFunction function,const char* owner) noexcept=0;
 virtual Status claim_device(int,const char*) noexcept { return Status::failure(Error::PinUnavailable,"board device pin claims are not supported"); }
 virtual Status claim_peripheral(int gpio,PinFunction function,PeripheralSignal signal,const char* owner) noexcept=0;
 virtual Status release(int gpio,const char* owner) noexcept=0;
 virtual Status release_owner(const char* owner) noexcept=0;
 virtual bool is_claimed(int gpio) const noexcept=0;
 virtual const char* owner(int gpio) const noexcept=0;
 virtual PinFunction function(int gpio) const noexcept=0;
};
}
