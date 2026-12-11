# DEXTRION SDK

Hardware-independent modular IoT foundation for ESP-IDF, written in C++.

**Target:** ESP-IDF 6.1.x  
**Package:** ESP-IDF Component Manager (dextrion_sdk)  
**Current version:** 0.13.0

## Implemented foundation

- Dependency-aware module lifecycle, deterministic startup and reverse shutdown.
- Configure/start rollback when a module fails.
- Explicit ServiceContext; no mandatory global service singletons.
- ResourceManager with fixed-capacity claims, per-profile limits, reserved capacity, runtime memory budgets and owner-based release.
- Unified IBoardProfile/BoardProfileBuilder contract for built-in and custom hardware.
- Central PinManager provides exclusive physical GPIO ownership shared by GPIO and peripheral services.
- Profile-aware GPIO configuration with an optional ESP-IDF hardware adapter and lifecycle cleanup.
- Explicit initial output level and input pull configuration; no implicit output-level default.
- Declarative Waveshare ESP32-S3-Relay-1CH-U profile using the same validation and ResourceManager path.
- SDK identity/version API.
- Hardware-independent PhysicalButtonGate for debounced local-button confirmation with a bounded timeout; reusable by CORE and Bridge adapters.

## Add to an ESP-IDF project

```yaml
dependencies:
  dextrion_sdk:
    git: https://github.com/forbill/dextrion-sdk.git
    version: main
```

The base component does not require the ESP-IDF GPIO driver. To include the ESP-IDF GPIO hardware adapter, enable CONFIG_DEXTRION_ENABLE_ESP_IDF_GPIO in the project configuration. GPIO contracts and managers remain available independently of that adapter.

## GPIO usage

Include dextrion/sdk_gpio.hpp and enable the optional adapter when using the built-in ESP-IDF implementation:

```cpp
dextrion::EspIdfGpioHardware gpio_hardware;
dextrion::PinManager pins(profile);
dextrion::GpioManager gpio(pins, gpio_hardware);
services.pins = &pins;
services.gpio = &gpio;
```

Output level is mandatory. The ESP-IDF adapter preloads the output latch before enabling output mode. Successful module shutdown resets pins to input with pulls disabled; failed shutdown retains ownership.

## Optional API headers

- dextrion/sdk.hpp тАФ base SDK identity and module runtime.
- dextrion/sdk_gpio.hpp тАФ GPIO manager and hardware adapter.
- dextrion/sdk_resources.hpp тАФ board profile and resource manager.
- dextrion/sdk_peripherals.hpp тАФ pin mapping and UART/I2C/SPI contracts.

## Peripheral pin mapping

Board profiles declare explicit signal routes with add_route(gpio, PinFunction::Uart, PeripheralSignal::UartTx). PeripheralPinMapper atomically reserves complete UART, I2C or SPI signal sets and the corresponding controller budget. The Waveshare profile deliberately defines no external UART/I2C/SPI routes because the connector routing has not been verified. UART/I2C/SPI service interfaces are platform contracts; ESP-IDF hardware adapters are not implemented yet.

## Boundaries

- Board profiles are opt-in and declarative; including one never initializes hardware.
- Product logic and protocol drivers are separate modules.
- No SolarLogger, Deye or Solarman-specific code belongs in this SDK.
- ResourceManager and GpioManager use fixed-capacity tables and are not thread-safe; serialize claims/releases through the application control task or protect them externally.
- Hardware profile values must be checked against the exact board/module revision. ESP-IDF builds and hardware validation remain required before production use.

## Board devices and logical controls

`BoardProfile` describes both physical GPIO reservations and logical onboard devices. A logical device (for example `relay_1`) maps to its board-owned GPIO through a `RelayDefinition`; application code addresses the logical name rather than hard-coding a GPIO number.

```cpp
auto relay = devices.relay("relay_1");
relay.on();
relay.off();
relay.toggle();
auto state = relay.state();
```

The board profile stores relay active polarity as `Unknown`, `Low`, or `High`. `RelayDriver::begin()` refuses to configure the output while polarity is `Unknown`, returning `ConfigurationIncomplete` without touching the relay GPIO. `state()` reports the last commanded output state; it is not contact feedback unless a feedback input is added to the board definition and driver. `toggle()` is the single supported toggle command; no `inverse` alias is provided.

Onboard device pins are reserved from normal user GPIO allocation. `PinManager` grants access only when a registered logical device claims its exact mapped pin.

### Waveshare ESP32-S3-Relay-1CH-U relay polarity

The onboard `relay_1` is mapped to GPIO47. The board profile uses `RelayActiveLevel::High` (HIGH=ON, LOW=OFF), based on a hardware-tested configuration for this board: https://github.com/sitnikov/dtsu666-victron-meter-emulator. Relay contacts must be wired and protected according to the board manufacturer instructions; never switch an unknown or energized load during bring-up.

## Unified command registry

CommandRegistry is the shared execution entry point for transports such as Web API and MQTT. Register a logical device once; transports pass the device id and command name to execute() and consume the same typed result.

~~~cpp
dextrion::CommandRegistry commands;
commands.register_relay(relay);
auto result = commands.execute("relay_1", "toggle");
if (result) {
    // result.has_state and result.state contain the commanded state
}
~~~

Relay commands are on, off, toggle, and read-only state. Unknown names (including inverse) return CommandNotFound. The registry uses fixed-capacity storage and copies registered device ids. `get_devices(ids, capacity, count)` enumerates registered device ids as borrowed views; `get_methods(device_id, methods, count)` returns the registered method metadata (`name`, `kind`, `description`) as a borrowed view; `CommandMethodKind::Action` marks commands that change/control a device and `CommandMethodKind::Read` marks read-only methods. Register metadata in static-lifetime arrays (typically `static constexpr`). The registry is not thread-safe; serialize registration, execution, and metadata access with the application control task or protect it externally. ServiceContext::commands exposes the same registry to modules and future transport adapters. This SDK layer does not itself start an HTTP server or MQTT client.
## Board-driven hardware services

Board profiles declare logical buttons and their electrical/timing properties. The SDK ButtonService owns GPIO configuration, debounce, press classification and long-press factory reset. Applications consume semantic events only; see docs/requirements/SDK-ARCH-001-board-driven-hardware-services.md.
## System telemetry

The SDK provides a vendor-neutral SystemMetricsService for the ten established CORE health metrics: uptime, internal free/minimum/largest-block heap, reset reason, MQTT sent/error counters, persistent reboot count, and optional per-core CPU utilization. Initialize NVS before calling start(); the boot counter is stored in the separate dx_system namespace. Bind the stable device UID before encoding.

UdbV1Encoder serializes these readings using the existing Cloud-compatible solarlogger.udb.v1 envelope. It emits only Good samples, includes the source UID and UTC sample time, and enforces the 512-byte wire limit. CPU values remain unavailable unless FreeRTOS runtime statistics are enabled and a valid sampling window has been collected.

This is intentionally not the experimental solarlogger.telemetry/1 durable journal. The SDK does not yet own MQTT credentials, TLS sessions, or the MQTT connection lifecycle; applications pass the encoded envelope to their active transport. The historical core.* key prefix is retained for Cloud compatibility.
