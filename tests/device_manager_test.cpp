#include "dextrion/core/device_manager.hpp"
#include <cassert>
#include <cstring>

class FakeGpio final : public dextrion::IGpioService {
public:
    dextrion::Status configure_input(int, dextrion::GpioPull, const char*) noexcept override { return dextrion::Status::success(); }
    dextrion::Status configure_output(int gpio, dextrion::GpioLevel level, const char* owner) noexcept override {
        configured = true; pin = gpio; last = level; who = owner; ++configure_calls;
        return dextrion::Status::success();
    }
    dextrion::Status configure_device_output(int gpio, dextrion::GpioLevel level, const char* owner) noexcept override {
        return configure_output(gpio, level, owner);
    }
    dextrion::Status write_output(int gpio, dextrion::GpioLevel level, const char* owner) noexcept override {
        if (!configured || gpio != pin || !who || std::strcmp(who, owner) != 0)
            return dextrion::Status::failure(dextrion::Error::PinNotClaimed, "not owned");
        last = level; ++write_calls; return dextrion::Status::success();
    }
    dextrion::Status release(int, const char*) noexcept override { return dextrion::Status::success(); }
    dextrion::Status release_owner(const char*) noexcept override { return dextrion::Status::success(); }
    bool is_claimed(int gpio) const noexcept override { return configured && gpio == pin; }

    bool configured{false};
    int pin{-1};
    dextrion::GpioLevel last{dextrion::GpioLevel::Low};
    const char* who{nullptr};
    int configure_calls{0};
    int write_calls{0};
};

int main() {
    FakeGpio gpio;
    dextrion::RelayDefinition unknown{"relay_1", 1, 47, dextrion::RelayActiveLevel::Unknown};
    dextrion::RelayDriver blocked(gpio, unknown);
    assert(blocked.begin().error == dextrion::Error::ConfigurationIncomplete);
    assert(!gpio.configured && gpio.configure_calls == 0); // unknown polarity never touches GPIO
    assert(blocked.on().error == dextrion::Error::DeviceNotReady);
    assert(blocked.toggle().error == dextrion::Error::DeviceNotReady);

    dextrion::RelayDefinition active_low{"relay_1", 1, 47, dextrion::RelayActiveLevel::Low};
    dextrion::RelayDriver relay(gpio, active_low);
    assert(relay.begin());
    assert(gpio.configured && gpio.pin == 47 && gpio.last == dextrion::GpioLevel::High); // safe OFF

    dextrion::DeviceManager devices;
    assert(devices.register_relay(relay));
    assert(devices.relay_count() == 1);
    assert(devices.register_relay(relay).error == dextrion::Error::DeviceAlreadyRegistered);

    auto handle = devices.relay("relay_1");
    assert(handle.state().commanded_state == dextrion::RelayState::Off);
    assert(handle.on());
    assert(gpio.last == dextrion::GpioLevel::Low);
    assert(handle.state().commanded_state == dextrion::RelayState::On);
    assert(handle.toggle()); // ON -> OFF
    assert(gpio.last == dextrion::GpioLevel::High);
    assert(handle.state().commanded_state == dextrion::RelayState::Off);
    assert(handle.toggle()); // OFF -> ON
    assert(gpio.last == dextrion::GpioLevel::Low);
    assert(handle.state().commanded_state == dextrion::RelayState::On);
    assert(handle.off());
    assert(gpio.last == dextrion::GpioLevel::High);
    assert(handle.state().commanded_state == dextrion::RelayState::Off);
    assert(gpio.configure_calls == 1 && gpio.write_calls == 4);
    assert(devices.relay("missing").on().error == dextrion::Error::DeviceNotFound);
}
