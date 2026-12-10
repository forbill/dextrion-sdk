#include "dextrion/sdk.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include "esp_log.h"
namespace board=dextrion::boards::waveshare::esp32_s3_relay_1ch_u;
extern "C" void app_main(){
    dextrion::ResourceManager resources(board::kResourceLimits,board::kResourceLimitCount);
    dextrion::ServiceContext services{};services.resources=&resources;
    const auto gpio=resources.usage(dextrion::ResourceKind::Gpio);
    const auto uart=resources.usage(dextrion::ResourceKind::Uart);
    const auto i2c=resources.usage(dextrion::ResourceKind::I2c);
    const auto ledc=resources.usage(dextrion::ResourceKind::LedcChannel);
    const auto power=resources.usage(dextrion::ResourceKind::Power3v3MilliAmps);
    const auto sdk=dextrion::info();
    ESP_LOGI("dextrion","%s %u.%u.%u",sdk.name,(unsigned)sdk.major,(unsigned)sdk.minor,(unsigned)sdk.patch);
    ESP_LOGI("board","%s / target %s",board::kBoardId,board::kIdfTarget);
    ESP_LOGI("board","CPU %u cores at up to %u MHz; SRAM %lu; PSRAM %lu; flash %lu bytes",
        (unsigned)board::kCpuCores,(unsigned)board::kCpuMaxMhz,(unsigned long)board::kInternalSramBytes,
        (unsigned long)board::kPsramBytes,(unsigned long)board::kFlashBytes);
    ESP_LOGI("board","Relay GPIO%d; RS485 GPIO%d/%d/DE%d; RTC GPIO%d/%d/INT%d",
        board::pins::kRelay1,board::pins::kRs485Tx,board::pins::kRs485Rx,board::pins::kRs485Direction,
        board::pins::kRtcScl,board::pins::kRtcSda,board::pins::kRtcInterrupt);
    ESP_LOGI("resources","GPIO %u available; UART %u; I2C %u; LEDC %u; external 3V3 budget %u mA",
        (unsigned)gpio.available,(unsigned)uart.available,(unsigned)i2c.available,
        (unsigned)ledc.available,(unsigned)power.available);
    const auto claim=resources.claim(dextrion::ResourceKind::LedcChannel,2,"demo-indicator");
    if(claim){ESP_LOGI("resources","demo-indicator reserved 2 LEDC channels");resources.release_owner("demo-indicator");}
    else ESP_LOGE("resources","claim rejected: %s",claim.message);
    // Profile smoke test only: deliberately do not energize the relay.
}
