#include "dextrion/core/gpio_manager.hpp"
#include "dextrion/core/pin_manager.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"

#include <cassert>
#include <cstring>

class FakeGpioHardware final : public dextrion::IGpioHardware {
public:
    bool fail_config{false};
    bool fail_reset{false};
    int configured_gpio{-1};
    int reset_gpio{-1};
    dextrion::GpioLevel output_level{dextrion::GpioLevel::Low};
    dextrion::GpioPull input_pull{dextrion::GpioPull::None};

    dextrion::Status configure_input(int gpio, dextrion::GpioPull pull) noexcept override {
        if (fail_config) return dextrion::Status::failure(dextrion::Error::GpioHardwareFailure, "mock config failure");
        configured_gpio = gpio; input_pull = pull; return dextrion::Status::success();
    }
    dextrion::Status configure_output(int gpio, dextrion::GpioLevel level) noexcept override {
        if (fail_config) return dextrion::Status::failure(dextrion::Error::GpioHardwareFailure, "mock config failure");
        configured_gpio = gpio; output_level = level; return dextrion::Status::success();
    }
    dextrion::Status write_output(int gpio, dextrion::GpioLevel level) noexcept override { configured_gpio = gpio; output_level = level; return dextrion::Status::success(); }
    dextrion::Status reset(int gpio) noexcept override {
        if (fail_reset) return dextrion::Status::failure(dextrion::Error::GpioHardwareFailure, "mock reset failure");
        reset_gpio = gpio; return dextrion::Status::success();
    }
};

int main() {
    dextrion::BoardProfile profile{};
    assert(dextrion::boards::waveshare::esp32_s3_relay_1ch_u::make_profile(profile));
    FakeGpioHardware hardware;
    dextrion::PinManager pins(profile);
    dextrion::GpioManager gpio(pins, hardware);

    assert(!gpio.configure_output(47, dextrion::GpioLevel::Low, "relay"));
    assert(gpio.configure_device_output(47, dextrion::GpioLevel::High, "relay_1"));
    assert(gpio.is_claimed(47));
    assert(gpio.write_output(47, dextrion::GpioLevel::Low, "relay_1"));
    assert(!gpio.write_output(47, dextrion::GpioLevel::High, "wrong-owner"));
    assert(gpio.release(47, "relay_1"));
    assert(!gpio.configure_input(19, dextrion::GpioPull::None, "usb"));
    assert(!gpio.configure_input(3, dextrion::GpioPull::None, "unknown"));

    assert(gpio.configure_output(1, dextrion::GpioLevel::High, "module-a"));
    assert(hardware.configured_gpio == 1);
    assert(hardware.output_level == dextrion::GpioLevel::High);
    assert(gpio.is_claimed(1));
    assert(gpio.mode(1) == dextrion::GpioMode::Output);
    assert(std::strcmp(gpio.owner(1), "module-a") == 0);

    const auto duplicate = gpio.configure_input(1, dextrion::GpioPull::Up, "module-b");
    assert(!duplicate && duplicate.error == dextrion::Error::PinAlreadyClaimed);

    assert(gpio.configure_input(2, dextrion::GpioPull::Down, "module-b"));
    assert(hardware.input_pull == dextrion::GpioPull::Down);
    assert(!gpio.release(1, "module-b"));

    hardware.fail_reset = true;
    assert(!gpio.release(1, "module-a"));
    assert(gpio.is_claimed(1)); // A failed hardware reset must retain ownership.
    hardware.fail_reset = false;
    assert(gpio.release(1, "module-a"));
    assert(hardware.reset_gpio == 1);
    assert(!gpio.is_claimed(1));

    hardware.fail_config = true;
    const auto failed_config = gpio.configure_output(1, dextrion::GpioLevel::Low, "module-c");
    assert(!failed_config && failed_config.error == dextrion::Error::GpioHardwareFailure);
    assert(!gpio.is_claimed(1)); // Failed configuration must not leave a phantom claim.
    hardware.fail_config = false;

    assert(gpio.configure_output(1, dextrion::GpioLevel::Low, "module-b"));
    assert(gpio.release_owner("module-b"));
    assert(!gpio.is_claimed(1) && !gpio.is_claimed(2));
    assert(!gpio.configure_input(1, dextrion::GpioPull::None, "123456789012345678901234"));
    return 0;
}
