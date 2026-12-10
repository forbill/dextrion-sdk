# DEXTRION SDK

Hardware-independent modular IoT foundation for ESP-IDF, written in C++.

**Target:** ESP-IDF 6.1.x  
**Package:** ESP-IDF Component Manager (`dextrion_sdk`)  
**Current version:** 0.6.0

## Implemented foundation
- Dependency-aware module lifecycle, deterministic startup and reverse shutdown.
- Configure/start rollback when a module fails.
- Explicit ServiceContext; no mandatory global service singletons.
- ResourceManager with fixed-capacity claims, per-profile limits, reserved capacity, runtime memory budgets and owner-based release.
- Unified IBoardProfile/BoardProfileBuilder contract for built-in and custom hardware.
- Profile-aware GPIO pin ownership manager with module-lifecycle cleanup.
- Declarative Waveshare ESP32-S3-Relay-1CH-U profile using the same validation and ResourceManager path.
- SDK identity/version API.

## Resource-aware architecture
Each board profile declares silicon capabilities, physical memory, clock limits, onboard peripherals, pin reservations and allocatable peripheral budgets. Modules reserve resources through `ServiceContext::resources` before initializing drivers. The manager rejects claims exceeding the active profile's available budget.

Internal heap and PSRAM start fully reserved. Platform startup must update those limits from live ESP-IDF heap-capability readings, retaining a safety margin. Memory claims are accounting reservations: allocations must still use the correct heap capabilities and be freed normally. Physical memory capacities are never treated as free application memory.

The Waveshare profile exposes only two confirmed user GPIOs for allocation and keeps the 3.3 V external-current budget locked until board consumption is measured. GPIO pin ownership is enforced by `GpioManager`: only explicitly allocatable pins may be claimed, duplicate pin claims are rejected, and successful module shutdown releases its pins.

## Add to an ESP-IDF project
In the consuming component manifest:

    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.6.0"

Select a built-in or custom profile through the common API. See `docs/board_profiles.md` and `examples/waveshare_esp32_s3_relay_1ch_u`.

## Important boundaries
- Board profiles are opt-in and declarative; including one never initializes hardware.
- Product logic and protocol drivers are separate modules.
- No SolarLogger, Deye or Solarman-specific code belongs in this SDK.
- ResourceManager is fixed-capacity and not thread-safe; make claims/releases from the application control task or protect it externally.
- Hardware profile values must be checked against the exact board/module revision. ESP-IDF builds and hardware validation remain required before production use.

## Planned services
GPIO electrical configuration adapters, Wi-Fi/network, MQTT, HTTP, OTA, storage, diagnostics, command registry, task stack enforcement and runtime power measurement.
