#pragma once
#include "dextrion/services/button_service.hpp"

namespace dextrion {

// Owns profile-driven board services and their startup/shutdown order.
class BoardRuntime {
public:
    BoardRuntime() noexcept = default;
    BoardRuntime(const BoardRuntime&) = delete;
    BoardRuntime& operator=(const BoardRuntime&) = delete;

    esp_err_t start(const BoardProfile& profile) noexcept {
        if (started_) return ESP_ERR_INVALID_STATE;
        const esp_err_t reset_result = FactoryResetService::apply_pending();
        if (reset_result != ESP_OK) return reset_result;
        if (profile.button_count == 0) { started_ = true; return ESP_OK; }
        const esp_err_t result = buttons_.start(profile);
        if (result == ESP_OK) started_ = true;
        return result;
    }
    void stop() noexcept {
        buttons_.stop();
        started_ = false;
    }
    ButtonService& buttons() noexcept { return buttons_; }
    const ButtonService& buttons() const noexcept { return buttons_; }
    bool started() const noexcept { return started_; }

private:
    ButtonService buttons_{};
    bool started_{false};
};

} // namespace dextrion
