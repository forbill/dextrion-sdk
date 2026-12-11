#pragma once

#include <cstddef>
#include <cstdint>
#include "dextrion/core/board_profile.hpp"
#include "esp_err.h"

namespace dextrion {

enum class ButtonEvent : std::uint8_t { ShortPress, LongPress };
struct ButtonEventRecord {
    const char* id{nullptr};
    ButtonEvent event{ButtonEvent::ShortPress};
    std::uint64_t pressed_at_ms{0};
};

// SDK-owned ESP-IDF button runtime. The application consumes semantic events;
// it never configures or reads the physical GPIO.
class ButtonService {
public:
    ButtonService() noexcept = default;
    ButtonService(const ButtonService&) = delete;
    ButtonService& operator=(const ButtonService&) = delete;
    ~ButtonService();

    esp_err_t start(const BoardProfile& profile) noexcept;
    bool wait_for_event(const char* button_id, ButtonEvent wanted,
                        std::uint32_t timeout_ms) noexcept;
    void stop() noexcept;
    bool running() const noexcept { return task_ != nullptr; }

private:
    static void task_entry(void* arg) noexcept;
    void run() noexcept;

    struct RuntimeButton {
        const char* id{nullptr};
        int gpio{-1};
        bool active_high{false};
        bool pull_up{false};
        bool pull_down{false};
        bool factory_reset_on_long_press{false};
        std::uint32_t debounce_ms{60};
        std::uint32_t long_press_ms{0};
        bool stable_active{false};
        bool candidate_active{false};
        bool candidate_valid{false};
        bool long_sent{false};
        bool emit_short_on_release{false};
        std::uint64_t candidate_since_ms{0};
        std::uint64_t pressed_since_ms{0};
    };
    static constexpr std::size_t kMaxButtons = 8;
    RuntimeButton buttons_[kMaxButtons]{};
    std::size_t button_count_{0};
    void* queue_{nullptr};
    void* task_{nullptr};
};

class FactoryResetService {
public:
    // Must run before any application service opens NVS.
    static esp_err_t apply_pending() noexcept;
};

} // namespace dextrion
