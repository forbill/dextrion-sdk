# DEXTRION SDK

Hardware-independent modular IoT foundation for ESP-IDF, written in C++.

**Target:** ESP-IDF 6.1.x  
**Package:** ESP-IDF Component Manager (dextrion_sdk)  
**Current version:** 0.3.0

## What it provides now
- Deterministic module lifecycle manager.
- Dependency validation and topological startup ordering.
- Configure-all / start-all phases and reverse-order shutdown.
- Rollback of configured/running modules when startup fails.
- Shared, explicit ServiceContext with optional service interfaces.
- Declarative board profile for Waveshare ESP32-S3-Relay-1CH-U.
- SDK identity/version API.

## Design direction
DEXTRION standardizes reusable firmware infrastructure: lifecycle, service context, GPIO ownership, Wi-Fi/network, MQTT, HTTP, OTA, storage, diagnostics and capability/command registry. Product logic and hardware protocol drivers are separate modules.

Board profiles are opt-in hardware descriptions. The generic SDK core remains independent of any particular board. No SolarLogger, Deye or Solarman-specific behavior belongs in the SDK.

## Add to an ESP-IDF project
In the consuming component manifest:
    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.3.0"

Include `dextrion/sdk.hpp` and link `dextrion_sdk`. To select Waveshare, include `dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp`. See `examples/waveshare_esp32_s3_relay_1ch_u`.

## Lifecycle contract
Register modules before calling start_all(). Module objects are not owned by ModuleManager and must outlive it. Each module declares dependency names and implements configure, start, stop, and optional health. stop must safely release resources after either successful configure or start. Calls are made from one application/control task; the manager is not thread-safe.

## Status
Lifecycle and service-context foundation and the Waveshare board metadata profile are implemented. The profile is declarative; board drivers, GPIO reservation enforcement and full ESP-IDF 6.1 build validation remain in progress. Wi-Fi/MQTT/HTTP/OTA/GPIO interfaces are not implemented drivers yet.
