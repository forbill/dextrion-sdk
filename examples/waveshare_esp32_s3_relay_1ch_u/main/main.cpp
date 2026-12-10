#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include "esp_log.h"
namespace board=dextrion::boards::waveshare::esp32_s3_relay_1ch_u;
extern "C" void app_main() {
 ESP_LOGI("dextrion-board","Selected board: %s",board::kBoardId);
 ESP_LOGI("dextrion-board","Target: %s, flash: %u MB, PSRAM: %s",board::kIdfTarget,(unsigned)board::kFlashSizeMb,board::kHasPsram?"yes":"no");
 ESP_LOGI("dextrion-board","Relay CH1 GPIO: %d",board::relay::kChannel1Gpio);
 ESP_LOGI("dextrion-board","RS485 TX/RX/DE: %d/%d/%d",board::rs485::kTxGpio,board::rs485::kRxGpio,board::rs485::kDirectionGpio);
 ESP_LOGI("dextrion-board","RTC SCL/SDA/INT: %d/%d/%d address=0x%02X",board::rtc::kSclGpio,board::rtc::kSdaGpio,board::rtc::kInterruptGpio,(unsigned)board::rtc::kI2cAddress);
 // Profile smoke test only: deliberately do not energize the relay.
}
