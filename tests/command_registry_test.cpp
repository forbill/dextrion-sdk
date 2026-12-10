#include "dextrion/core/command_registry.hpp"

#include <cassert>
#include <cstring>

class FakeGpio final : public dextrion::IGpioService {
public:
    dextrion::Status configure_input(int, dextrion::GpioPull, const char*) noexcept override {
        return dextrion::Status::success();
    }
    dextrion::Status configure_output(int gpio, dextrion::GpioLevel level, const char* owner) noexcept override {
        configured = true;
        pin = gpio;
        last = level;
        who = owner;
        return dextrion::Status::success();
    }
    dextrion::Status write_output(int gpio, dextrion::GpioLevel level, const char* owner) noexcept override {
        if (!configured || gpio != pin || !who || std::strcmp(who, owner) != 0) {
            return dextrion::Status::failure(dextrion::Error::PinNotClaimed, "not owned");
        }
        last = level;
        ++writes;
        return dextrion::Status::success();
    }
    dextrion::Status release(int, const char*) noexcept override { return dextrion::Status::success(); }
    dextrion::Status release_owner(const char*) noexcept override { return dextrion::Status::success(); }
    bool is_claimed(int gpio) const noexcept override { return configured && gpio == pin; }

    bool configured{false};
    int pin{-1};
    int writes{0};
    dextrion::GpioLevel last{dextrion::GpioLevel::Low};
    const char* who{nullptr};
};

int main() {
    FakeGpio gpio;
    dextrion::RelayDefinition definition{"relay_1", 1, 47, dextrion::RelayActiveLevel::High};
    dextrion::RelayDriver relay(gpio, definition);
    assert(relay.begin());

    dextrion::CommandRegistry commands;
    assert(commands.register_relay(relay));
    assert(commands.size() == 1);
    assert(commands.register_relay(relay).error == dextrion::Error::DeviceAlreadyRegistered);

    auto result = commands.execute("relay_1", "state");
    assert(result && result.has_state && result.state == dextrion::RelayState::Off);
    assert(gpio.writes == 0); // state is read-only

    result = commands.execute("relay_1", "on");
    assert(result && result.has_state && result.state == dextrion::RelayState::On);
    assert(gpio.last == dextrion::GpioLevel::High);

    result = commands.execute("relay_1", "toggle");
    assert(result && result.state == dextrion::RelayState::Off);
    assert(gpio.last == dextrion::GpioLevel::Low);

    result = commands.execute("relay_1", "off");
    assert(result && result.state == dextrion::RelayState::Off);

    result = commands.execute("relay_1", "inverse");
    assert(result.status.error == dextrion::Error::CommandNotFound);
    assert(gpio.writes == 3);

    result = commands.execute("missing", "on");
    assert(result.status.error == dextrion::Error::DeviceNotFound);
    result = commands.execute("relay_1", nullptr);
    assert(result.status.error == dextrion::Error::InvalidArgument);

    // The registry owns a copy of the logical id, not the caller's buffer.
    char temporary_id[] = "custom";
    auto noop = +[](void*, const char*, dextrion::CommandResult&) noexcept {
        return dextrion::Status::success();
    };
    dextrion::CommandRegistry generic;
    assert(generic.register_handler(temporary_id, noop, nullptr));
    temporary_id[0] = 'X';
    assert(generic.execute("custom", "ping"));
}
