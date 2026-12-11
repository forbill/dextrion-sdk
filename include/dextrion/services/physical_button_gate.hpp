#pragma once

#include <cstdint>

namespace dextrion {

enum class PhysicalButtonGateState : std::uint8_t {
    Idle,
    WaitingForRelease,
    WaitingForPress,
    Confirmed,
    TimedOut,
};

// Hardware-independent gate for proving local access before starting a pairing session.
// `active` means the button is physically pressed (active-low GPIO adapters pass level == 0).
class PhysicalButtonGate {
public:
    void begin(std::uint64_t now_ms, bool active,
               std::uint32_t timeout_ms = 30000,
               std::uint32_t debounce_ms = 60) noexcept {
        deadline_ms_ = now_ms + timeout_ms;
        debounce_ms_ = debounce_ms;
        armed_ = !active;
        press_tracking_ = false;
        pressed_at_ms_ = 0;
        state_ = armed_ ? PhysicalButtonGateState::WaitingForPress
                        : PhysicalButtonGateState::WaitingForRelease;
    }

    PhysicalButtonGateState update(std::uint64_t now_ms, bool active) noexcept {
        if (state_ != PhysicalButtonGateState::WaitingForRelease &&
            state_ != PhysicalButtonGateState::WaitingForPress) return state_;
        if (now_ms >= deadline_ms_) {
            state_ = PhysicalButtonGateState::TimedOut;
            return state_;
        }
        if (!armed_) {
            if (!active) {
                armed_ = true;
                state_ = PhysicalButtonGateState::WaitingForPress;
            }
            return state_;
        }
        if (!active) {
            press_tracking_ = false;
            return state_;
        }
        if (!press_tracking_) {
            press_tracking_ = true;
            pressed_at_ms_ = now_ms;
            return state_;
        }
        if (now_ms - pressed_at_ms_ >= debounce_ms_)
            state_ = PhysicalButtonGateState::Confirmed;
        return state_;
    }

    PhysicalButtonGateState state() const noexcept { return state_; }
    bool confirmed() const noexcept { return state_ == PhysicalButtonGateState::Confirmed; }
    bool timed_out() const noexcept { return state_ == PhysicalButtonGateState::TimedOut; }

    std::uint32_t remaining_seconds(std::uint64_t now_ms) const noexcept {
        if (state_ != PhysicalButtonGateState::WaitingForRelease &&
            state_ != PhysicalButtonGateState::WaitingForPress) return 0;
        if (now_ms >= deadline_ms_) return 0;
        const std::uint64_t remaining = deadline_ms_ - now_ms;
        return static_cast<std::uint32_t>((remaining + 999U) / 1000U);
    }

private:
    std::uint64_t deadline_ms_{0};
    std::uint64_t pressed_at_ms_{0};
    std::uint32_t debounce_ms_{60};
    bool armed_{false};
    bool press_tracking_{false};
    PhysicalButtonGateState state_{PhysicalButtonGateState::Idle};
};

} // namespace dextrion