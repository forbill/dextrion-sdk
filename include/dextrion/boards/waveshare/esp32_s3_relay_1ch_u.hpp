#pragma once
#include <cstddef>
#include <cstdint>
#include "dextrion/core/resource_types.hpp"

// Declarative hardware profile. It does not initialize peripherals.
namespace dextrion::boards::waveshare::esp32_s3_relay_1ch_u {
inline constexpr char kBoardId[]="waveshare_esp32_s3_relay_1ch_u";
inline constexpr char kManufacturer[]="Waveshare";
inline constexpr char kModel[]="ESP32-S3-Relay-1CH-U";
inline constexpr char kIdfTarget[]="esp32s3";
inline constexpr std::uint8_t kSocGpioCount=45;
inline constexpr std::uint32_t kFlashBytes=16U*1024U*1024U;
inline constexpr std::uint32_t kPsramBytes=8U*1024U*1024U; // ESP32-S3R8 / N16R8
inline constexpr std::uint32_t kInternalSramBytes=512U*1024U; // SoC physical SRAM, not free heap
inline constexpr std::uint32_t kRtcSramBytes=16U*1024U;
inline constexpr std::uint8_t kCpuCores=2;
inline constexpr std::uint16_t kCpuMaxMhz=240;
inline constexpr bool kHasWifi=true;
inline constexpr bool kHasBluetoothLe=true;
inline constexpr bool kUsesExternalSmaAntenna=true;
inline constexpr std::uint16_t kBoardSupplyMilliVolts=5000;
inline constexpr std::uint16_t kRegulator3v3MaxMilliAmps=2000; // absolute regulator rating; not an external load allowance
inline constexpr std::uint16_t kRelayMaxMilliAmps=10000;
inline constexpr std::uint16_t kRelayMaxAcVolts=250;
inline constexpr std::uint16_t kRelayMaxDcVolts=30;
inline constexpr std::uint8_t kRelayChannels=1;

namespace pins {
inline constexpr int kRelay1=47;
inline constexpr int kRs485Tx=17;
inline constexpr int kRs485Rx=18;
inline constexpr int kRs485Direction=21;
inline constexpr int kRtcScl=38;
inline constexpr int kRtcSda=39;
inline constexpr int kRtcInterrupt=40;
inline constexpr int kUsbDm=19;
inline constexpr int kUsbDp=20;
inline constexpr int kBootButton=0;
inline constexpr int kSh1Gpio1=1;
inline constexpr int kSh1Gpio2=2;
inline constexpr int kInternalReserved[]={33,34,35,36,37};
}
namespace onboard {
inline constexpr std::uint8_t kRs485UartIndex=1;
inline constexpr std::uint8_t kRtcI2cAddress=0x51; // PCF85063
inline constexpr bool kRs485Isolated=true;
inline constexpr bool kRelayNormallyOpen=true;
inline constexpr bool kRelayActiveLevelVerified=false;
}

// Limits are board-usable resources, not just raw SoC peripheral counts.
// Only GPIO1/GPIO2 are counted as user-allocatable until all expansion-header
// signal routing is confirmed. 3V3 load budget is fully reserved until measured.
inline constexpr ResourceLimit kResourceLimits[] = {
    {ResourceKind::Gpio,2,0},
    {ResourceKind::Uart,3,1},              // UART1 is wired to onboard RS485
    {ResourceKind::I2c,2,1},                // one controller used by onboard RTC
    {ResourceKind::Spi,2,0},                // two general-purpose SPI controllers
    {ResourceKind::LedcChannel,8,0},
    {ResourceKind::McpwmUnit,2,0},
    {ResourceKind::TwaiController,1,0},
    {ResourceKind::I2sPort,2,0},
    {ResourceKind::AdcUnit,2,0},
    {ResourceKind::Power3v3MilliAmps,2000,2000} // no external current budget until board load is measured
};
inline constexpr std::size_t kResourceLimitCount=sizeof(kResourceLimits)/sizeof(kResourceLimits[0]);
}
