# Development

## Consumer project
The repository is an ESP-IDF component package, not a standalone ESP-IDF project. A consumer declares it in a component manifest:

    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.6.0"

The complete minimal consumer project is in examples/basic_app. From that directory, use the normal ESP-IDF workflow: idf.py set-target esp32s3, then idf.py build.

## Board profiles and resource budgets
Select one board profile at build time and normalize it with load_board_profile(). Create a ResourceManager and GpioManager from that profile, then inject them as ServiceContext::resources and ServiceContext::gpio. A module must claim resources during configure using its own module name as owner. ModuleManager releases a module's claims after a successful stop and during successful startup rollback. If stop fails, claims remain held to prevent another module from taking over potentially active hardware.

Memory limits start fully reserved. During platform startup, query live free heap/PSRAM and call ResourceManager::update_limit(kind, free_bytes, safety_reserve_bytes). Modules must claim memory before allocating large buffers. Claims are accounting reservations; code must still use the correct ESP-IDF heap capabilities and free allocations normally.

ResourceManager enforces declared budgets, not arbitrary allocations made outside the service. GpioManager enforces exclusive pin ownership, but platform-specific adapters must still configure the actual ESP-IDF GPIO mode. Task stack enforcement, CPU-load policies and runtime power measurement need dedicated services. ResourceManager is fixed-capacity and not thread-safe.

Current profile:
- Waveshare ESP32-S3-Relay-1CH-U: docs/boards/waveshare_esp32_s3_relay_1ch_u.md


### GPIO pin ownership

```cpp
// board_profile implements IBoardProfile (built-in or custom).
dextrion::BoardProfile profile{};
auto status = dextrion::load_board_profile(board_profile, profile);
if (!status) { /* stop startup */ }

dextrion::GpioManager gpio(profile);
dextrion::ServiceContext services{};
services.gpio = &gpio;

// In a module's configure():
return services.gpio->claim(1, dextrion::GpioMode::Output, name());
```

A claim reserves a physical pin for one module. The profile must explicitly mark it as an allocatable user pin. `GpioMode` is recorded as the requested mode; this manager does not yet call ESP-IDF GPIO configuration APIs or drive the pin. A platform GPIO adapter will apply electrical configuration in a later stage. On successful module shutdown, ModuleManager releases all pins owned by that module; failed shutdown retains them.

## Release quality gates
- Resolve the package from a clean Component Manager cache.
- Build examples with ESP-IDF 6.1.x for supported targets.
- Compile public headers as C++ with warnings enabled.
- Add host tests for lifecycle and resource allocation.
- Verify dependency ordering, missing dependencies, cycles, rollback, reverse shutdown, resource exhaustion and automatic release.
- Check generic SDK code for product- and vendor-specific dependencies.

## Coding rules
- Keep board pin maps and peripheral wiring out of generic services.
- Avoid global singletons; inject services through ServiceContext.
- Declare module dependencies explicitly by stable module name.
- Claim all module resources before initializing drivers; use the module's exact name as the claim owner.
- Keep service interfaces hardware-independent; place ESP-IDF implementations in adapters.
- Never let the core depend on application/product modules.
