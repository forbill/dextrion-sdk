# DEXTRION SDK

Hardware-independent modular IoT foundation for ESP-IDF, written in C++.

**Target:** ESP-IDF 6.1.x  
**Package:** ESP-IDF Component Manager (`dextrion_sdk`)  
**Current version:** 0.9.0

## Implemented foundation
- Dependency-aware module lifecycle, deterministic startup and reverse shutdown.
- Configure/start rollback when a module fails.
- Explicit ServiceContext; no mandatory global service singletons.
- ResourceManager with fixed-capacity claims, per-profile limits, reserved capacity, runtime memory budgets and owner-based release.
- Unified IBoardProfile/BoardProfileBuilder contract for built-in and custom hardware.
- Central PinManager provides exclusive physical GPIO ownership shared by GPIO and peripheral services.
- Profile-aware GPIO configuration with an ESP-IDF hardware adapter and lifecycle cleanup.
- Explicit initial output level and input pull configuration; no implicit output-level default.
- Declarative Waveshare ESP32-S3-Relay-1CH-U profile using the same validation and ResourceManager path.
- SDK identity/version API.

## GPIO usage
```cpp
dextrion::EspIdfGpioHardware gpio_hardware;
dextrion::PinManager pins(profile);
dextrion::GpioManager gpio(pins, gpio_hardware);
services.pins = &pins;
services.gpio = &gpio;

// In a module's configure():
return services.gpio->configure_output(
    1, dextrion::GpioLevel::Low, name()
);

// Or configure an input:
return services.gpio->configure_input(
    2, dextrion::GpioPull::Up, name()
);
```

Output level is mandatory. The ESP-IDF adapter preloads the output latch before enabling output mode. Successful module shutdown resets pins to input with pulls disabled; failed shutdown retains ownership.

## Add to an ESP-IDF project
```yaml
dependencies:
  dextrion_sdk:
    git: https://github.com/forbill/dextrion-sdk.git
    version: "^0.9.0"
```

UART/I2C/SPI services use the shared `PeripheralPinMapper` and PinManager. Controller budgets are reserved separately through ResourceManager.

## Boundaries
- Board profiles are opt-in and declarative; including one never initializes hardware.
- Product logic and protocol drivers are separate modules.
- No SolarLogger, Deye or Solarman-specific code belongs in this SDK.
- ResourceManager and GpioManager use fixed-capacity tables and are not thread-safe; serialize claims/releases through the application control task or protect them externally.
- Hardware profile values must be checked against the exact board/module revision. ESP-IDF builds and hardware validation remain required before production use.

## Peripheral pin mapping
Board profiles declare explicit signal routes with `add_route(gpio, PinFunction::Uart, PeripheralSignal::UartTx)`. `PeripheralPinMapper` atomically reserves complete UART, I2C or SPI signal sets and the corresponding controller budget. The Waveshare profile deliberately defines no external UART/I2C/SPI routes because the connector routing has not been verified. UART/I2C/SPI service interfaces are platform contracts; ESP-IDF hardware adapters are not implemented yet.

## Peripheral pin mapping
Add only verified routes to a board profile with `add_route(gpio, PinFunction::Uart, PeripheralSignal::UartTx)`. Use `PeripheralPinMapper` to claim complete signal sets. The Waveshare profile deliberately defines no external UART/I2C/SPI routes because the available connector routing has not been verified.
