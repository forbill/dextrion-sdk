#include "dextrion/sdk.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include "esp_log.h"

namespace board=dextrion::boards::waveshare::esp32_s3_relay_1ch_u;

extern "C" void app_main() {
    dextrion::ResourceManager resources(board::kResourceLimits,board::kResourceLimitCount);
    dextrion::ServiceContext services{};
    services.resources=&resources;

    const auto ledc=resources.usage(dextrion::ResourceKind::LedcChannel);
    ESP_LOGI("dextrion","%s %u.%u.%u",dextrion::info().name,
             (unsigned)dextrion::info().major,(unsigned)dextrion::info().minor,
             (unsigned)dextrion::info().patch);
    ESP_LOGI("board","%s / target %s",board::kBoardId,board::kIdfTarget);
    ESP_LOGI("board","CPU %u cores at up to %u MHz; internal SRAM %lu bytes; PSRAM %lu bytes; flash %lu bytes",
             (unsigned)board::kCpuCores,(unsigned)board::kCpuMaxMhz,
             (unsigned long)board::kInternalSramBytes,(unsigned long)board::kPsramBytes,
             (unsigned long)board::kFlashBytes);
    ESP_LOGI("board","Relay GPIO%d; RS485 GPIO%d/%d/DE%d; RTC GPIO%d/%d/INT%d",
             board::pins::kRelay1,board::pins::kRs485Tx,board::pins::kRs485Rx,
             board::pins::kRs485Direction,board::pins::kRtcScl,board::pins::kRtcSda,
             board::pins::kRtcInterrupt);
    ESP_LOGI("resources","LEDC channels: %u total, %u available",
             (unsigned)ledc.capacity,(unsigned)ledc.available);

    // Demonstrate a budget claim. Modules must claim resources before initializing drivers.
    const auto claim=resources.claim(dextrion::ResourceKind::LedcChannel,2,"demo-indicator");
    if (claim) {
        ESP_LOGI("resources","demo-indicator reserved 2 LEDC channels");
        resources.release_owner("demo-indicator");
    } else {
        ESP_LOGE("resources","claim rejected: %s",claim.message);
    }
    // This profile example intentionally does not energize the relay.
}
