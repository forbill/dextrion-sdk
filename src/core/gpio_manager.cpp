#include "dextrion/core/gpio_manager.hpp"

#include <cstring>

namespace dextrion {

Status GpioManager::validate_claim(int gpio, const char* owner_name, Claim*& free_slot) noexcept {
    free_slot = nullptr;
    if (gpio < 0 || !owner_name || !*owner_name || std::strlen(owner_name) >= 24) {
        return Status::failure(Error::InvalidArgument, "invalid GPIO claim");
    }

    const auto* pin = profile_.find_pin(gpio);
    if (!pin || !pin->allocatable || pin->role != PinRole::User) {
        return Status::failure(Error::PinUnavailable, "GPIO is not allocatable in the active board profile");
    }

    for (auto& claim : claims_) {
        if (claim.active && claim.gpio == gpio) {
            return Status::failure(Error::PinAlreadyClaimed, "GPIO is already claimed");
        }
        if (!claim.active && !free_slot) free_slot = &claim;
    }

    if (!free_slot) return Status::failure(Error::PinClaimTableFull, "GPIO claim table is full");
    return Status::success();
}

void GpioManager::store_claim(Claim& slot, int gpio, GpioMode mode_value, const char* owner_name) noexcept {
    slot.gpio = gpio;
    slot.mode = mode_value;
    std::memcpy(slot.owner.data(), owner_name, std::strlen(owner_name) + 1);
    slot.active = true;
}

Status GpioManager::configure_input(int gpio, GpioPull pull, const char* owner_name) noexcept {
    Claim* slot = nullptr;
    const auto validation = validate_claim(gpio, owner_name, slot);
    if (!validation) return validation;

    const auto configured = hardware_.configure_input(gpio, pull);
    if (!configured) return configured;

    store_claim(*slot, gpio, GpioMode::Input, owner_name);
    return Status::success();
}

Status GpioManager::configure_output(int gpio, GpioLevel initial_level, const char* owner_name) noexcept {
    Claim* slot = nullptr;
    const auto validation = validate_claim(gpio, owner_name, slot);
    if (!validation) return validation;

    const auto configured = hardware_.configure_output(gpio, initial_level);
    if (!configured) return configured;

    store_claim(*slot, gpio, GpioMode::Output, owner_name);
    return Status::success();
}

Status GpioManager::release(int gpio, const char* owner_name) noexcept {
    if (gpio < 0 || !owner_name || !*owner_name) {
        return Status::failure(Error::InvalidArgument, "invalid GPIO release");
    }

    for (auto& claim : claims_) {
        if (claim.active && claim.gpio == gpio && std::strcmp(claim.owner.data(), owner_name) == 0) {
            const auto reset_status = hardware_.reset(gpio);
            if (!reset_status) return reset_status;
            claim.active = false;
            claim.gpio = -1;
            claim.owner[0] = '\0';
            return Status::success();
        }
    }
    return Status::failure(Error::PinNotClaimed, "GPIO claim not found for owner");
}

Status GpioManager::release_owner(const char* owner_name) noexcept {
    if (!owner_name || !*owner_name) {
        return Status::failure(Error::InvalidArgument, "invalid GPIO owner");
    }

    Status first_error = Status::success();
    for (auto& claim : claims_) {
        if (claim.active && std::strcmp(claim.owner.data(), owner_name) == 0) {
            const auto reset_status = hardware_.reset(claim.gpio);
            if (!reset_status) {
                if (first_error) first_error = reset_status;
                continue;
            }
            claim.active = false;
            claim.gpio = -1;
            claim.owner[0] = '\0';
        }
    }
    return first_error;
}

bool GpioManager::is_claimed(int gpio) const noexcept {
    for (const auto& claim : claims_) {
        if (claim.active && claim.gpio == gpio) return true;
    }
    return false;
}

GpioMode GpioManager::mode(int gpio) const noexcept {
    for (const auto& claim : claims_) {
        if (claim.active && claim.gpio == gpio) return claim.mode;
    }
    return GpioMode::Input;
}

const char* GpioManager::owner(int gpio) const noexcept {
    for (const auto& claim : claims_) {
        if (claim.active && claim.gpio == gpio) return claim.owner.data();
    }
    return nullptr;
}

} // namespace dextrion
