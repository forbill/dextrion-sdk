#include "dextrion/core/command_registry.hpp"
#include <cassert>
#include <cstring>

class FakeGpio final : public dextrion::IGpioService {
public:
    dextrion::Status configure_input(int, dextrion::GpioPull, const char*) noexcept override { return dextrion::Status::success(); }
    dextrion::Status configure_output(int gpio, dextrion::GpioLevel level, const char* owner) noexcept override {
        configured = true; pin = gpio; last = level; who = owner; return dextrion::Status::success();
    }
    dextrion::Status write_output(int gpio, dextrion::GpioLevel level, const char* owner) noexcept override {
        if (!configured || gpio != pin || !who || std::strcmp(who, owner) != 0)
            return dextrion::Status::failure(dextrion::Error::PinNotClaimed, "not owned");
        last = level; ++writes; return dextrion::Status::success();
    }
    dextrion::Status release(int, const char*) noexcept override { return dextrion::Status::success(); }
    dextrion::Status release_owner(const char*) noexcept override { return dextrion::Status::success(); }
    bool is_claimed(int gpio) const noexcept override { return configured && gpio == pin; }
    bool configured{false}; int pin{-1}; int writes{0};
    dextrion::GpioLevel last{dextrion::GpioLevel::Low}; const char* who{nullptr};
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

    const dextrion::CommandMethod* methods = nullptr;
    std::size_t method_count = 0;
    assert(commands.get_methods("relay_1", methods, method_count));
    assert(methods && method_count == 4);
    assert(std::strcmp(methods[0].name, "on") == 0);
    assert(methods[0].kind == dextrion::CommandMethodKind::Action);
    assert(std::strcmp(methods[1].name, "off") == 0);
    assert(std::strcmp(methods[2].name, "toggle") == 0);
    assert(std::strcmp(methods[3].name, "state") == 0);
    assert(methods[3].kind == dextrion::CommandMethodKind::Read);

    const char* ids[2]{};
    std::size_t device_count = 0;
    assert(commands.get_devices(ids, 2, device_count));
    assert(device_count == 1 && std::strcmp(ids[0], "relay_1") == 0);
    assert(commands.get_devices(nullptr, 0, device_count).error == dextrion::Error::ResourceLimitExceeded);
    assert(commands.get_devices(ids, 0, device_count).error == dextrion::Error::ResourceLimitExceeded);

    auto result = commands.execute("relay_1", "state");
    assert(result && result.has_state && result.state == dextrion::RelayState::Off);
    assert(gpio.writes == 0);
    result = commands.execute("relay_1", "on");
    assert(result && result.state == dextrion::RelayState::On && gpio.last == dextrion::GpioLevel::High);
    result = commands.execute("relay_1", "toggle");
    assert(result && result.state == dextrion::RelayState::Off && gpio.last == dextrion::GpioLevel::Low);
    result = commands.execute("relay_1", "off");
    assert(result && result.state == dextrion::RelayState::Off);
    result = commands.execute("relay_1", "inverse");
    assert(result.status.error == dextrion::Error::CommandNotFound && gpio.writes == 3);
    assert(commands.execute("missing", "on").status.error == dextrion::Error::DeviceNotFound);
    assert(commands.execute("relay_1", nullptr).status.error == dextrion::Error::InvalidArgument);
    assert(commands.get_methods("missing", methods, method_count).error == dextrion::Error::DeviceNotFound);
    assert(commands.get_methods(nullptr, methods, method_count).error == dextrion::Error::InvalidArgument);

    static constexpr dextrion::CommandMethod custom_methods[] = {
        {"ping", dextrion::CommandMethodKind::Action, "Check device availability"},
        {"info", dextrion::CommandMethodKind::Read, "Read device information"},
    };
    char temporary_id[] = "custom";
    auto noop = +[](void*, const char*, dextrion::CommandResult&) noexcept { return dextrion::Status::success(); };
    dextrion::CommandRegistry generic;
    assert(generic.register_handler(temporary_id, noop, nullptr, custom_methods, 2));
    temporary_id[0] = 'X';
    assert(generic.execute("custom", "ping"));
    assert(generic.get_methods("custom", methods, method_count));
    assert(method_count == 2 && std::strcmp(methods[1].name, "info") == 0);
    static constexpr dextrion::CommandMethod duplicate_methods[] = {
        {"same", dextrion::CommandMethodKind::Action, "First"},
        {"same", dextrion::CommandMethodKind::Read, "Duplicate"},
    };
    assert(generic.register_handler("invalid", noop, nullptr, duplicate_methods, 2).error == dextrion::Error::InvalidArgument);
    assert(generic.register_handler("invalid", noop, nullptr, nullptr, 1).error == dextrion::Error::InvalidArgument);
}
