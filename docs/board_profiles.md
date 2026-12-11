# Board profiles

Every board, including built-in boards, follows one contract: `IBoardProfile::configure(BoardProfileBuilder&)`. The SDK does not have a separate initialization path for custom hardware.

## Use a built-in profile

```cpp
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include "dextrion/core/resource_manager.hpp"

dextrion::BoardProfile profile{};
auto status = dextrion::boards::waveshare::esp32_s3_relay_1ch_u::make_profile(profile);
if (!status) { /* handle invalid profile */ }
dextrion::ResourceManager resources(profile);
```

## Define a custom board

Implement the same interface and fill the same builder. There is no custom-only manager or resource path.

```cpp
class MyBoard final : public dextrion::IBoardProfile {
public:
    dextrion::Status configure(dextrion::BoardProfileBuilder& b) const noexcept override {
        b.identity("my_board", "Maker", "Controller Rev A", "esp32s3")
         .soc(45, 2, 240, true, true)
         .gpio_index_limit(49)
         .memory(8*1024*1024, 512*1024, 16*1024, 8*1024*1024)
         .electrical(5000, 1000)
         .add_pin(4, dextrion::PinRole::User, true, "header GPIO")
         .add_pin(5, dextrion::PinRole::Reserved, false, "external flash CS")
         .resource(dextrion::ResourceKind::Gpio, 49, 47)
         .resource(dextrion::ResourceKind::Uart, 3, 2);
        return dextrion::Status::success();
    }
};

MyBoard source;
dextrion::BoardProfile profile{};
auto status = dextrion::load_board_profile(source, profile);
if (!status) { /* fail early; do not start modules */ }
dextrion::ResourceManager resources(profile);
```

## Override a built-in profile

A derived profile can call the built-in profile's `configure()` and then override settings through the same builder. Repeating `resource(kind, ...)` replaces that resource's values; identity, SoC, memory and electrical setters replace their complete respective groups. Call `clear_pins()` before supplying a revised pin map; duplicate GPIO numbers are rejected.

```cpp
struct RevB : dextrion::boards::waveshare::esp32_s3_relay_1ch_u::Profile {
    dextrion::Status configure(dextrion::BoardProfileBuilder& b) const noexcept override {
        auto status = Profile::configure(b);
        if (!status) return status;
        b.clear_pins().add_pin(7, dextrion::PinRole::User, true, "revised header");
        return dextrion::Status::success();
    }
};
```

## Contract and safety

- `BoardProfileBuilder` is the only construction API for built-in and custom profiles.
- `load_board_profile()` runs the same validation for every profile.
- Duplicate GPIO numbers, out-of-range pins, allocatable non-user pins, invalid resource limits and incomplete SoC identity are rejected.
- The normalized `BoardProfile` is fixed-size and allocation-free; the ResourceManager consumes it directly.
- A profile is descriptive metadata, not peripheral initialization. Board code must not start drivers or configure pins.
- The profile author is responsible for truthful electrical limits and routing. Validation can catch structural mistakes, not verify physical wiring.

## Logical buttons

Use BoardProfileBuilder::add_button() to declare a stable logical ID, GPIO, active level, pull configuration, debounce interval, long-press threshold and optional factory-reset action. The SDK ButtonService discovers these declarations from the normalized profile; application code must not configure or read the underlying GPIO. A long-press reset is owned by the SDK and its pending NVS erase is applied before application services initialize NVS.


After loading the normalized profile, pass it to BoardRuntime::start(). The runtime discovers declared devices and starts their SDK services. Boards without buttons may omit button declarations; BoardRuntime still starts successfully.
