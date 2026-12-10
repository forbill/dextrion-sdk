#include "dextrion/sdk.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include "esp_heap_caps.h"
#include "esp_log.h"
namespace board=dextrion::boards::waveshare::esp32_s3_relay_1ch_u;
extern "C" void app_main(){
    dextrion::BoardProfile profile{};
    const auto profileStatus=board::make_profile(profile);
    if(!profileStatus){ESP_LOGE("board","invalid board profile: %s",profileStatus.message);return;}
    dextrion::ResourceManager resources(profile);
    dextrion::ServiceContext services{};services.resources=&resources;

    const auto internalFree=static_cast<std::uint32_t>(heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));
    const auto psramFree=static_cast<std::uint32_t>(heap_caps_get_free_size(MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT));
    const auto internalReserve=internalFree>16U*1024U?16U*1024U:internalFree;
    const auto psramReserve=psramFree>32U*1024U?32U*1024U:psramFree;
    const auto internalStatus=resources.update_limit(dextrion::ResourceKind::InternalHeapBytes,internalFree,internalReserve);
    const auto psramStatus=resources.update_limit(dextrion::ResourceKind::PsramHeapBytes,psramFree,psramReserve);

    const auto gpio=resources.usage(dextrion::ResourceKind::Gpio);
    const auto uart=resources.usage(dextrion::ResourceKind::Uart);
    const auto i2c=resources.usage(dextrion::ResourceKind::I2c);
    const auto ledc=resources.usage(dextrion::ResourceKind::LedcChannel);
    const auto power=resources.usage(dextrion::ResourceKind::Power3v3MilliAmps);
    const auto internal=resources.usage(dextrion::ResourceKind::InternalHeapBytes);
    const auto psram=resources.usage(dextrion::ResourceKind::PsramHeapBytes);
    const auto sdk=dextrion::info();

    ESP_LOGI("dextrion","%s %u.%u.%u",sdk.name,(unsigned)sdk.major,(unsigned)sdk.minor,(unsigned)sdk.patch);
    ESP_LOGI("board","%s / target %s",board::kBoardId,board::kIdfTarget);
    ESP_LOGI("board","CPU %u cores at up to %u MHz; SRAM %lu; PSRAM %lu; flash %lu bytes",
        (unsigned)board::kCpuCores,(unsigned)board::kCpuMaxMhz,(unsigned long)board::kInternalSramBytes,
        (unsigned long)board::kPsramBytes,(unsigned long)board::kFlashBytes);
    ESP_LOGI("board","Relay GPIO%d; RS485 GPIO%d/%d/DE%d; RTC GPIO%d/%d/INT%d",
        board::pins::kRelay1,board::pins::kRs485Tx,board::pins::kRs485Rx,board::pins::kRs485Direction,
        board::pins::kRtcScl,board::pins::kRtcSda,board::pins::kRtcInterrupt);
    ESP_LOGI("resources","GPIO %lu; UART %lu; I2C %lu; LEDC %lu; 3V3 current budget %lu mA",
        (unsigned long)gpio.available,(unsigned long)uart.available,(unsigned long)i2c.available,
        (unsigned long)ledc.available,(unsigned long)power.available);
    ESP_LOGI("memory","internal free %lu (budget %lu, status %s); PSRAM free %lu (budget %lu, status %s)",
        (unsigned long)internalFree,(unsigned long)internal.available,internalStatus?"ok":"error",
        (unsigned long)psramFree,(unsigned long)psram.available,psramStatus?"ok":"error");
    ESP_LOGI("resources","resource service %s",services.resources?"attached":"missing");

    const auto claim=resources.claim(dextrion::ResourceKind::LedcChannel,2,"demo-indicator");
    if(claim){ESP_LOGI("resources","demo-indicator reserved 2 LEDC channels");resources.release_owner("demo-indicator");}
    else ESP_LOGE("resources","claim rejected: %s",claim.message);
    // Profile smoke test only: deliberately do not energize the relay.
}
