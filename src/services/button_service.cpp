#include "dextrion/services/button_service.hpp"
#include <cstring>
#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
namespace dextrion {
namespace {
constexpr std::uint32_t kResetMagic = 0x44585253u;
RTC_NOINIT_ATTR std::uint32_t g_reset_magic;
RTC_NOINIT_ATTR std::uint32_t g_reset_magic_inverse;
}
ButtonService::~ButtonService() { stop(); }
esp_err_t ButtonService::start(const BoardProfile& profile) noexcept {
    if (task_) return ESP_ERR_INVALID_STATE;
    if (profile.button_count == 0 || profile.button_count > kMaxButtons) return ESP_ERR_INVALID_ARG;
    button_count_ = profile.button_count;
    for (std::size_t i = 0; i < button_count_; ++i) {
        const auto& src = profile.buttons[i]; auto& dst = buttons_[i];
        dst.id=src.id; dst.gpio=src.gpio; dst.active_high=src.active_high;
        dst.pull_up=src.pull==ButtonPull::Up; dst.pull_down=src.pull==ButtonPull::Down;
        dst.factory_reset_on_long_press=src.factory_reset_on_long_press;
        dst.debounce_ms=src.debounce_ms; dst.long_press_ms=src.long_press_ms;
        gpio_config_t cfg{}; cfg.pin_bit_mask=1ULL<<static_cast<unsigned>(dst.gpio);
        cfg.mode=GPIO_MODE_INPUT; cfg.pull_up_en=dst.pull_up?GPIO_PULLUP_ENABLE:GPIO_PULLUP_DISABLE;
        cfg.pull_down_en=dst.pull_down?GPIO_PULLDOWN_ENABLE:GPIO_PULLDOWN_DISABLE;
        cfg.intr_type=GPIO_INTR_DISABLE;
        const esp_err_t err=gpio_config(&cfg); if(err!=ESP_OK){stop();return err;}
        const bool active=(gpio_get_level(static_cast<gpio_num_t>(dst.gpio))!=0)==dst.active_high;
        dst.stable_active=active; dst.candidate_active=active; dst.candidate_valid=false;
        dst.long_sent=false; dst.emit_short_on_release=false; dst.pressed_since_ms=active?static_cast<std::uint64_t>(esp_timer_get_time()/1000):0;
    }
    QueueHandle_t q=xQueueCreate(8,sizeof(ButtonEventRecord)); if(!q){stop();return ESP_ERR_NO_MEM;}
    queue_=q; TaskHandle_t task=nullptr;
    if(xTaskCreate(&ButtonService::task_entry,"dx_buttons",3072,this,tskIDLE_PRIORITY+3,&task)!=pdPASS){
        vQueueDelete(q);queue_=nullptr;stop();return ESP_ERR_NO_MEM;
    }
    task_=task;return ESP_OK;
}
void ButtonService::task_entry(void* arg) noexcept { static_cast<ButtonService*>(arg)->run(); vTaskDelete(nullptr); }
void ButtonService::run() noexcept {
    for(;;){
        const std::uint64_t now=static_cast<std::uint64_t>(esp_timer_get_time()/1000);
        for(std::size_t i=0;i<button_count_;++i){
            auto& b=buttons_[i];
            const bool raw=(gpio_get_level(static_cast<gpio_num_t>(b.gpio))!=0)==b.active_high;
            if(raw!=b.stable_active){
                if(!b.candidate_valid||b.candidate_active!=raw){b.candidate_active=raw;b.candidate_since_ms=now;b.candidate_valid=true;}
                else if(now-b.candidate_since_ms>=b.debounce_ms){
                    b.stable_active=raw;b.candidate_valid=false;
                    if(raw){b.pressed_since_ms=now;b.long_sent=false;b.emit_short_on_release=true;}
                    else if(!b.long_sent&&b.emit_short_on_release&&b.pressed_since_ms!=0){
                        ButtonEventRecord event{b.id,ButtonEvent::ShortPress,b.pressed_since_ms};
                        (void)xQueueSend(static_cast<QueueHandle_t>(queue_),&event,0);b.pressed_since_ms=0;b.emit_short_on_release=false;
                    }
                }
            }else b.candidate_valid=false;
            if(b.stable_active&&!b.long_sent&&b.pressed_since_ms!=0&&b.long_press_ms!=0&&now-b.pressed_since_ms>=b.long_press_ms){
                b.long_sent=true;ButtonEventRecord event{b.id,ButtonEvent::LongPress,b.pressed_since_ms};
                (void)xQueueSend(static_cast<QueueHandle_t>(queue_),&event,0);
                if(b.factory_reset_on_long_press){g_reset_magic=kResetMagic;g_reset_magic_inverse=~kResetMagic;esp_restart();}
            }
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
bool ButtonService::wait_for_event(const char* id,ButtonEvent wanted,std::uint32_t timeout_ms) noexcept {
    if (!queue_ || !id) return false;
    ButtonEventRecord stale{};
    while (xQueueReceive(static_cast<QueueHandle_t>(queue_), &stale, 0) == pdTRUE) {}
    const std::uint64_t wait_started_ms = static_cast<std::uint64_t>(esp_timer_get_time() / 1000);
    const TickType_t started = xTaskGetTickCount();
    const TickType_t total = pdMS_TO_TICKS(timeout_ms);
    for(;;){const TickType_t elapsed=xTaskGetTickCount()-started;if(elapsed>=total)return false;
        ButtonEventRecord event{};if(xQueueReceive(static_cast<QueueHandle_t>(queue_),&event,total-elapsed)!=pdTRUE)return false;
        if(event.id&&std::strcmp(event.id,id)==0&&event.event==wanted&&event.pressed_at_ms>=wait_started_ms)return true;
    }
}
void ButtonService::stop() noexcept {
    if(task_){vTaskDelete(static_cast<TaskHandle_t>(task_));task_=nullptr;}
    if(queue_){vQueueDelete(static_cast<QueueHandle_t>(queue_));queue_=nullptr;}
    for(std::size_t i=0;i<button_count_;++i)(void)gpio_reset_pin(static_cast<gpio_num_t>(buttons_[i].gpio));
    button_count_=0;
}
esp_err_t FactoryResetService::apply_pending() noexcept {
    if(g_reset_magic!=kResetMagic||g_reset_magic_inverse!=~kResetMagic)return ESP_OK;
    const esp_err_t result = nvs_flash_erase();
    if (result == ESP_OK) { g_reset_magic = 0; g_reset_magic_inverse = 0; }
    return result;
}
} // namespace dextrion
