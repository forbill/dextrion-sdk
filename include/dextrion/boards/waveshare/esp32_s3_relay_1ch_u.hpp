#pragma once
#include <cstddef>
#include <cstdint>
// Waveshare ESP32-S3-Relay-1CH-U hardware metadata. Declarative only.
namespace dextrion::boards::waveshare::esp32_s3_relay_1ch_u {
inline constexpr char kBoardId[]="waveshare_esp32_s3_relay_1ch_u";
inline constexpr char kManufacturer[]="Waveshare";
inline constexpr char kModel[]="ESP32-S3-Relay-1CH-U";
inline constexpr char kIdfTarget[]="esp32s3";
inline constexpr std::uint32_t kFlashSizeMb=16;
inline constexpr bool kHasPsram=true; // ESP32-S3R8 module
inline constexpr bool kHasWifi=true;
inline constexpr bool kHasBluetoothLe=true;
inline constexpr bool kUsesExternalAntenna=true; // U variant, SMA
namespace relay { inline constexpr int kChannel1Gpio=47; inline constexpr unsigned kChannelCount=1; /* Active polarity must be verified per revision. */ }
namespace rs485 { inline constexpr int kTxGpio=17; inline constexpr int kRxGpio=18; inline constexpr int kDirectionGpio=21; inline constexpr bool kHalfDuplex=true; }
namespace rtc { inline constexpr int kSclGpio=38; inline constexpr int kSdaGpio=39; inline constexpr int kInterruptGpio=40; inline constexpr std::uint8_t kI2cAddress=0x51; }
namespace expansion {
inline constexpr int kSh1Gpio1=1; inline constexpr int kSh1Gpio2=2;
inline constexpr int kHeaderGpios[]={3,4,5,6,7,8,9,10,11,12,13,14};
inline constexpr std::size_t kHeaderGpioCount=sizeof(kHeaderGpios)/sizeof(kHeaderGpios[0]);
}
namespace system_pins {
inline constexpr int kBootButtonGpio=0; inline constexpr int kUsbDmGpio=19; inline constexpr int kUsbDpGpio=20;
inline constexpr int kUart0TxGpio=43; inline constexpr int kUart0RxGpio=44;
inline constexpr int kInternalReservedGpios[]={33,34,35,36,37};
}
inline constexpr unsigned kSupplyVoltage=5;
} // namespace dextrion::boards::waveshare::esp32_s3_relay_1ch_u
