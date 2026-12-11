#pragma once
#include <cstddef>
#include <cstdint>
#include "dextrion/core/resource_types.hpp"
#include "dextrion/core/board_profile.hpp"

// Declarative hardware profile. It does not initialize peripherals.
namespace dextrion::boards::waveshare::esp32_s3_relay_1ch_u {
inline constexpr char kBoardId[]="waveshare_esp32_s3_relay_1ch_u";
inline constexpr char kManufacturer[]="Waveshare";
inline constexpr char kModel[]="ESP32-S3-Relay-1CH-U";
inline constexpr char kIdfTarget[]="esp32s3";
inline constexpr std::uint8_t kSocGpioCount=45;
inline constexpr std::uint32_t kFlashBytes=16U*1024U*1024U;
inline constexpr std::uint32_t kPsramBytes=8U*1024U*1024U;
inline constexpr std::uint32_t kInternalSramBytes=512U*1024U;
inline constexpr std::uint32_t kRtcSramBytes=16U*1024U;
inline constexpr std::uint8_t kCpuCores=2;
inline constexpr std::uint16_t kCpuMaxMhz=240;
inline constexpr bool kHasWifi=true;
inline constexpr bool kHasBluetoothLe=true;
inline constexpr bool kUsesExternalSmaAntenna=true;
inline constexpr std::uint16_t kBoardSupplyMilliVolts=5000;
inline constexpr std::uint16_t kRegulator3v3MaxMilliAmps=2000;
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
inline constexpr std::uint8_t kRtcI2cAddress=0x51;
inline constexpr bool kRs485Isolated=true;
inline constexpr bool kRelayNormallyOpen=true;
inline constexpr bool kRelayActiveLevelVerified=true;
// HIGH=ON is confirmed by a hardware-tested ESPHome configuration for this board.
// Reference: https://github.com/sitnikov/dtsu666-victron-meter-emulator (relay_pin).
}
// Reserved includes pins occupied by onboard functions plus pins not confirmed
// as routed to user connectors. Only GPIO1/GPIO2 are currently allocatable.
inline constexpr ResourceLimit kResourceLimits[] = {
    {ResourceKind::Gpio,45,43},
    {ResourceKind::Uart,3,1},              // UART1 is wired to onboard RS485
    {ResourceKind::I2c,2,1},                // one controller used by onboard RTC
    {ResourceKind::Spi,2,2},                // no complete external SPI pin set verified
    {ResourceKind::LedcChannel,8,6},        // at most two outputs on confirmed user GPIOs
    {ResourceKind::McpwmUnit,2,2},          // no verified external MCPWM pin set
    {ResourceKind::TwaiController,1,1},     // no onboard CAN transceiver
    {ResourceKind::I2sPort,2,2},            // no verified external I2S pin set
    {ResourceKind::AdcUnit,2,1},            // conservative single ADC unit allowance
    {ResourceKind::Power3v3MilliAmps,2000,2000},
    {ResourceKind::InternalHeapBytes,kInternalSramBytes,kInternalSramBytes},
    {ResourceKind::PsramHeapBytes,kPsramBytes,kPsramBytes}
};
inline constexpr std::size_t kResourceLimitCount=sizeof(kResourceLimits)/sizeof(kResourceLimits[0]);

class Profile : public IBoardProfile {
public:
    Status configure(BoardProfileBuilder& b) const noexcept override {
        b.identity(kBoardId,kManufacturer,kModel,kIdfTarget)
         // The SoC exposes 45 GPIOs whose numeric indices span 0..48.
         .soc(kSocGpioCount,kCpuCores,kCpuMaxMhz,kHasWifi,kHasBluetoothLe)
         .gpio_index_limit(49)
         .memory(kFlashBytes,kInternalSramBytes,kRtcSramBytes,kPsramBytes)
         .electrical(kBoardSupplyMilliVolts,kRegulator3v3MaxMilliAmps)
         .add_pin(pins::kRelay1,PinRole::OnboardPeripheral,false,"relay CH1")
         .add_relay("relay_1",1,pins::kRelay1,RelayActiveLevel::High)
         .add_pin(pins::kRs485Tx,PinRole::OnboardPeripheral,false,"RS485 TX")
         .add_pin(pins::kRs485Rx,PinRole::OnboardPeripheral,false,"RS485 RX")
         .add_pin(pins::kRs485Direction,PinRole::OnboardPeripheral,false,"RS485 DE")
         .add_pin(pins::kRtcScl,PinRole::OnboardPeripheral,false,"RTC SCL")
         .add_pin(pins::kRtcSda,PinRole::OnboardPeripheral,false,"RTC SDA")
         .add_pin(pins::kRtcInterrupt,PinRole::OnboardPeripheral,false,"RTC INT")
         .add_pin(pins::kUsbDm,PinRole::Usb,false,"USB D-")
         .add_pin(pins::kUsbDp,PinRole::Usb,false,"USB D+")
         .add_pin(pins::kBootButton,PinRole::BootStrap,false,"BOOT")
         .add_button("boot",pins::kBootButton,false,ButtonPull::Up,60,10000,true)
         .add_pin(pins::kSh1Gpio1,PinRole::User,true,"SH1 GPIO1")
         .add_pin(pins::kSh1Gpio2,PinRole::User,true,"SH1 GPIO2")
         .resource(ResourceKind::Gpio,45,43)
         .resource(ResourceKind::Uart,3,1)
         .resource(ResourceKind::I2c,2,1)
         .resource(ResourceKind::Spi,2,2)
         .resource(ResourceKind::LedcChannel,8,6)
         .resource(ResourceKind::McpwmUnit,2,2)
         .resource(ResourceKind::TwaiController,1,1)
         .resource(ResourceKind::I2sPort,2,2)
         .resource(ResourceKind::AdcUnit,2,1)
         .resource(ResourceKind::Power3v3MilliAmps,2000,2000)
         .resource(ResourceKind::InternalHeapBytes,kInternalSramBytes,kInternalSramBytes)
         .resource(ResourceKind::PsramHeapBytes,kPsramBytes,kPsramBytes);
        return Status::success();
    }
};
inline Status make_profile(BoardProfile& output) noexcept {
    return load_board_profile(Profile{},output);
}
}
