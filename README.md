# DEXTRION SDK

Hardware-independent modular IoT foundation for ESP-IDF, written in C++.

**Target:** ESP-IDF 6.1.x  
**Package:** ESP-IDF Component Manager (`dextrion_sdk`)  
**Current version:** 0.4.0

## Implemented foundation
- Dependency-aware module lifecycle, deterministic startup and reverse shutdown.
- Configure/start rollback when a module fails.
- Explicit ServiceContext; no mandatory global service singletons.
- ResourceManager with fixed-capacity claim records, per-profile limits, reserved capacity, owner-based release and usage snapshots.
- Declarative Waveshare ESP32-S3-Relay-1CH-U hardware/resource profile.
- SDK identity/version API.

## Resource-aware architecture
Each board profile declares silicon capabilities, physical memory, clock limits, onboard peripherals, pin reservations and allocatable peripheral budgets. Modules must reserve resources through `ServiceContext::resources` before initializing a driver. The manager rejects claims exceeding the active profile's available budget.

Physical memory values are capacities, not promises of free heap. Runtime memory allocation must additionally use ESP-IDF heap capabilities and live free-heap checks. GPIO quantity budgets do not replace pin-level ownership: the GPIO Manager will validate exact pin numbers and board routing.

## Add to an ESP-IDF project
In the consuming component manifest:

    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.4.0"

Select the Waveshare profile by including `dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp`. See `examples/waveshare_esp32_s3_relay_1ch_u`.

## Important boundaries
- Board profiles are opt-in and declarative; including one never initializes hardware.
- Product logic and protocol drivers are separate modules.
- No SolarLogger, Deye or Solarman-specific code belongs in this SDK.
- ResourceManager is not thread-safe; make claims/releases from the application control task or protect it externally.
- Hardware profile values must be checked against the exact board/module revision. ESP-IDF builds and hardware validation remain required before production use.

## Planned services
GPIO pin ownership, Wi-Fi/network, MQTT, HTTP, OTA, storage, diagnostics, command registry and runtime memory monitoring.
