#pragma once

#include <array>
#include <cstddef>

#include "dextrion/services/gpio_hardware.hpp"
#include "dextrion/services/service_context.hpp"
#include "dextrion/core/board_profile.hpp"

namespace dextrion {

class GpioManager final : public IGpioService {
public:
    static constexpr std::size_t kMaxClaims = BoardProfile::kMaxPins;

    GpioManager(const BoardProfile& profile, IGpioHardware& hardware) noexcept
        : profile_(profile), hardware_(hardware) {}

    Status configure_input(int gpio, GpioPull pull, const char* owner) noexcept override;
    Status configure_output(int gpio, GpioLevel initial_level, const char* owner) noexcept override;
    Status release(int gpio, const char* owner) noexcept override;
    Status release_owner(const char* owner) noexcept override;
    bool is_claimed(int gpio) const noexcept override;
    GpioMode mode(int gpio) const noexcept;
    const char* owner(int gpio) const noexcept;

private:
    struct Claim {
        int gpio{-1};
        GpioMode mode{GpioMode::Input};
        std::array<char, 24> owner{};
        bool active{false};
    };

    Status validate_claim(int gpio, const char* owner, Claim*& free_slot) noexcept;
    void store_claim(Claim& slot, int gpio, GpioMode mode, const char* owner) noexcept;

    BoardProfile profile_;
    IGpioHardware& hardware_;
    std::array<Claim, kMaxClaims> claims_{};
};

} // namespace dextrion
