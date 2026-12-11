#include "dextrion/services/system_metrics_service.hpp"

#include "esp_heap_caps.h"
#include "esp_system.h"
#include "esp_random.h"
#include "esp_timer.h"
#include "nvs.h"
#include "sdkconfig.h"

#include <cstdio>
#include <cstring>

#if CONFIG_FREERTOS_GENERATE_RUN_TIME_STATS
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#endif

namespace dextrion {
namespace {
constexpr char kNvsNamespace[] = "dx_system";
constexpr char kBootCountKey[] = "boot_count";

} // namespace

SystemMetricsService::SystemMetricsService() noexcept {
    constexpr const char* keys[kMetricCount] = {
        "core.uptime_seconds",
        "core.heap_free_bytes",
        "core.heap_minimum_bytes",
        "core.heap_largest_block_bytes",
        "core.reset_reason",
        "core.mqtt_sent_count",
        "core.mqtt_error_count",
        "core.reboot_count",
        "core.cpu0_percent",
        "core.cpu1_percent"
    };
    constexpr MetricUnit units[kMetricCount] = { MetricUnit::Seconds, MetricUnit::Bytes, MetricUnit::Bytes, MetricUnit::Bytes, MetricUnit::Count, MetricUnit::Count, MetricUnit::Count, MetricUnit::Count, MetricUnit::Percent, MetricUnit::Percent };
    for (std::size_t i = 0; i < kMetricCount; ++i) { samples_[i].key = keys[i]; samples_[i].unit = units[i]; }
}

bool SystemMetricsService::start() noexcept {
    if (started_) return true;
    const auto boot_a = esp_random();
    const auto boot_b = esp_random();
    std::snprintf(boot_id_, sizeof(boot_id_), "%08lx%08lx",
        static_cast<unsigned long>(boot_a), static_cast<unsigned long>(boot_b));
    nvs_handle_t handle{};
    if (nvs_open(kNvsNamespace, NVS_READWRITE, &handle) != ESP_OK) return false;

    std::uint32_t count = 0;
    const esp_err_t read_result = nvs_get_u32(handle, kBootCountKey, &count);
    bool ok = read_result == ESP_OK || read_result == ESP_ERR_NVS_NOT_FOUND;
    if (ok && count < UINT32_MAX) ++count;
    if (ok) ok = nvs_set_u32(handle, kBootCountKey, count) == ESP_OK &&
                 nvs_commit(handle) == ESP_OK;
    nvs_close(handle);

    if (ok) {
        reboot_count_ = count;
        reboot_count_valid_ = true;
    }
    started_ = true;
    return ok;
}

void SystemMetricsService::set_device_uid(const char* uid) noexcept {
    if (!uid) { device_uid_[0] = '\0'; return; }
    std::snprintf(device_uid_, sizeof(device_uid_), "%s", uid);
}

void SystemMetricsService::collect(std::uint32_t mqtt_sent,
                                   std::uint32_t mqtt_errors) noexcept {
    const auto now_us = esp_timer_get_time();
    const auto free_heap = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    const auto min_heap = esp_get_minimum_free_heap_size();
    const auto largest = heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);

    double cpu0 = 0.0;
    double cpu1 = 0.0;
    bool cpu_valid = false;
#if CONFIG_FREERTOS_GENERATE_RUN_TIME_STATS
    const auto idle0_handle = xTaskGetIdleTaskHandleForCore(0);
    const auto idle1_handle = xTaskGetIdleTaskHandleForCore(1);
    if (idle0_handle && idle1_handle) {
        TaskStatus_t idle0{}, idle1{};
        vTaskGetInfo(idle0_handle, &idle0, pdFALSE, eInvalid);
        vTaskGetInfo(idle1_handle, &idle1, pdFALSE, eInvalid);
        const auto idle0_now = static_cast<std::uint32_t>(idle0.ulRunTimeCounter);
        const auto idle1_now = static_cast<std::uint32_t>(idle1.ulRunTimeCounter);
        if (!cpu_window_initialized_) {
            cpu_window_initialized_ = true;
            cpu_previous_us_ = now_us;
            cpu_previous_idle0_ = idle0_now;
            cpu_previous_idle1_ = idle1_now;
        } else {
            const auto elapsed = now_us - cpu_previous_us_;
            if (elapsed >= 1000000) {
                const auto delta0 = static_cast<std::uint32_t>(idle0_now - cpu_previous_idle0_);
                const auto delta1 = static_cast<std::uint32_t>(idle1_now - cpu_previous_idle1_);
                cpu_previous_us_ = now_us;
                cpu_previous_idle0_ = idle0_now;
                cpu_previous_idle1_ = idle1_now;
                if (elapsed <= 30000000 &&
                    delta0 <= static_cast<std::uint64_t>(elapsed) * 11 / 10 &&
                    delta1 <= static_cast<std::uint64_t>(elapsed) * 11 / 10) {
                    const auto utilization = [elapsed](std::uint32_t idle) {
                        const double fraction = static_cast<double>(idle) / static_cast<double>(elapsed);
                        return fraction >= 1.0 ? 0.0 : 100.0 * (1.0 - fraction);
                    };
                    cpu_valid = true;
                    cpu0 = utilization(delta0);
                    cpu1 = utilization(delta1);
                }
            }
        }
    }
#endif

    const double values[kMetricCount] = {
        static_cast<double>(now_us) / 1000000.0,
        static_cast<double>(free_heap),
        static_cast<double>(min_heap),
        static_cast<double>(largest),
        static_cast<double>(esp_reset_reason()),
        static_cast<double>(mqtt_sent),
        static_cast<double>(mqtt_errors),
        static_cast<double>(reboot_count_),
        cpu0,
        cpu1
    };
    for (std::size_t i = 0; i < kMetricCount; ++i) {
        samples_[i].value = values[i];
        samples_[i].sampled_at_us = now_us;
        samples_[i].quality = ((i == 7 && !reboot_count_valid_) ||
                               (i >= 8 && !cpu_valid))
            ? MetricQuality::Unknown : MetricQuality::Good;
    }
}

const SystemMetricSample* SystemMetricsService::at(std::size_t index) const noexcept {
    return index < samples_.size() ? &samples_[index] : nullptr;
}

} // namespace dextrion
