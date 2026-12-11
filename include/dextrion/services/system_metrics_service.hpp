#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace dextrion {

enum class MetricQuality : std::uint8_t { Unknown, Good };

struct SystemMetricSample {
    const char* key{nullptr};
    double value{0.0};
    MetricQuality quality{MetricQuality::Unknown};
    std::int64_t sampled_at_us{0};
};

class SystemMetricsService final {
public:
    static constexpr std::size_t kMetricCount = 10;

    SystemMetricsService() noexcept;
    SystemMetricsService(const SystemMetricsService&) = delete;
    SystemMetricsService& operator=(const SystemMetricsService&) = delete;

    // Call after NVS has been initialized. Persists a monotonic boot counter.
    bool start() noexcept;
    void set_device_uid(const char* uid) noexcept;
    void collect(std::uint32_t mqtt_sent, std::uint32_t mqtt_errors) noexcept;

    const char* device_uid() const noexcept { return device_uid_; }
    const SystemMetricSample* at(std::size_t index) const noexcept;
    constexpr std::size_t size() const noexcept { return kMetricCount; }
    std::uint32_t reboot_count() const noexcept { return reboot_count_; }
    bool reboot_count_valid() const noexcept { return reboot_count_valid_; }

private:
    std::array<SystemMetricSample, kMetricCount> samples_{};
    char device_uid_[65]{};
    std::uint32_t reboot_count_{0};
    bool reboot_count_valid_{false};
    bool started_{false};
    bool cpu_window_initialized_{false};
    std::int64_t cpu_previous_us_{0};
    std::uint32_t cpu_previous_idle0_{0};
    std::uint32_t cpu_previous_idle1_{0};
};

} // namespace dextrion
