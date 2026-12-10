# Development

## Consumer project
The repository is an ESP-IDF component package, not a standalone ESP-IDF project. A consumer declares it in a component manifest:

    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.7.0"

The complete minimal consumer project is in examples/basic_app. From that directory, use the normal ESP-IDF workflow: idf.py set-target esp32s3, then idf.py build.

## GPIO configuration
Create the GPIO manager with the normalized board profile and a hardware implementation:

```cpp
dextrion::EspIdfGpioHardware gpio_hardware;
dextrion::GpioManager gpio(profile, gpio_hardware);
dextrion::ServiceContext services{};
services.gpio = &gpio;

// In a module's configure():
return services.gpio->configure_output(
    1, dextrion::GpioLevel::Low, name()
);

// Input with pull-up:
return services.gpio->configure_input(
    2, dextrion::GpioPull::Up, name()
);
```

Output initial level is mandatory; no default is provided. The adapter preloads the output latch before enabling output mode. Inputs explicitly select no pull, pull-up or pull-down. On successful module shutdown, pins are reset to input with pulls and interrupts disabled. If hardware configuration fails, no claim is recorded; if reset fails, ownership is retained.

Only pins explicitly marked allocatable with PinRole::User are available. A duplicate request returns PinAlreadyClaimed. Do not ignore a failed Status: propagate the error from configure().

## Resource and lifecycle rules
A module must claim resources during configure using its stable module name. ModuleManager releases claims after successful stop and startup rollback. If stop fails, claims remain held. ResourceManager and GpioManager use fixed-capacity tables and are not thread-safe; serialize access or protect externally.

## Release quality gates
- Resolve the package from a clean Component Manager cache.
- Build examples with ESP-IDF 6.1.x for supported targets.
- Compile public headers as C++ with warnings enabled.
- Add host tests for lifecycle and resource allocation.
- Verify dependency ordering, missing dependencies, cycles, rollback, reverse shutdown, resource exhaustion and automatic release.
- Check generic SDK code for product- and vendor-specific dependencies.
