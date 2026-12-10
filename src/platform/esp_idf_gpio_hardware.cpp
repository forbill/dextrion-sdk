#include "dextrion/platform/esp_idf_gpio_hardware.hpp"

#include "driver/gpio.h"
#include "esp_err.h"

namespace dextrion {
namespace {
Status gpio_error(esp_err_t error) noexcept {
    if (error == ESP_OK) return Status::success();
    return Status::failure(Error::GpioHardwareFailure, esp_err_to_name(error));
}
} // namespace

Status EspIdfGpioHardware::configure_input(int gpio, GpioPull pull) noexcept {
    if (gpio < 0 || gpio >= GPIO_NUM_MAX) {
        return Status::failure(Error::InvalidArgument, "invalid GPIO number");
    }
    gpio_config_t config{};
    config.pin_bit_mask = 1ULL << static_cast<unsigned>(gpio);
    config.mode = GPIO_MODE_INPUT;
    config.pull_up_en = (pull == GpioPull::Up) ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE;
    config.pull_down_en = (pull == GpioPull::Down) ? GPIO_PULLDOWN_ENABLE : GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;
    return gpio_error(gpio_config(&config));
}

Status EspIdfGpioHardware::configure_output(int gpio, GpioLevel initial_level) noexcept {
    if (gpio < 0 || gpio >= GPIO_NUM_MAX || !GPIO_IS_VALID_OUTPUT_GPIO(gpio)) {
        return Status::failure(Error::InvalidArgument, "GPIO cannot be used as output");
    }

    // Preload the output latch before enabling output to avoid an unintended startup pulse.
    const auto level = initial_level == GpioLevel::High ? 1U : 0U;
    const auto preload = gpio_set_level(static_cast<gpio_num_t>(gpio), level);
    if (preload != ESP_OK) return gpio_error(preload);

    gpio_config_t config{};
    config.pin_bit_mask = 1ULL << static_cast<unsigned>(gpio);
    config.mode = GPIO_MODE_OUTPUT;
    config.pull_up_en = GPIO_PULLUP_DISABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;
    return gpio_error(gpio_config(&config));
}

Status EspIdfGpioHardware::write_output(int gpio, GpioLevel level) noexcept {
    if (gpio < 0 || gpio >= GPIO_NUM_MAX || !GPIO_IS_VALID_OUTPUT_GPIO(gpio)) {
        return Status::failure(Error::InvalidArgument, "GPIO cannot be used as output");
    }
    return gpio_error(gpio_set_level(static_cast<gpio_num_t>(gpio), level == GpioLevel::High ? 1U : 0U));
}

Status EspIdfGpioHardware::reset(int gpio) noexcept {
    if (gpio < 0 || gpio >= GPIO_NUM_MAX) {
        return Status::failure(Error::InvalidArgument, "invalid GPIO number");
    }

    // Return to input with pulls and interrupts disabled; do not assume a safe output level.
    gpio_config_t config{};
    config.pin_bit_mask = 1ULL << static_cast<unsigned>(gpio);
    config.mode = GPIO_MODE_INPUT;
    config.pull_up_en = GPIO_PULLUP_DISABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;
    return gpio_error(gpio_config(&config));
}

} // namespace dextrion
