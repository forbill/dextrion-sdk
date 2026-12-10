# DEXTRION SDK

Hardware-independent modular IoT foundation for ESP-IDF, written in C++.

**Target:** ESP-IDF 6.1.x  
**Package:** ESP-IDF Component Manager (dextrion_sdk)  
**Current version:** 0.2.0

## What it provides now

- Deterministic module lifecycle manager.
- Dependency validation and topological startup ordering.
- Configure-all / start-all phases and reverse-order shutdown.
- Rollback of configured/running modules when startup fails.
- Shared, explicit ServiceContext with optional service interfaces.
- SDK identity/version API.

## Design direction

DEXTRION standardizes reusable firmware infrastructure: lifecycle, service context, GPIO ownership, Wi-Fi/network, MQTT, HTTP, OTA, storage, diagnostics and capability/command registry. Product logic and hardware protocol drivers are separate modules.

No SolarLogger, Deye, Solarman or board-specific behavior belongs in the SDK core.

## Add to an ESP-IDF project

In the consuming component manifest:

    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.2.0"

Then include dextrion/sdk.hpp and link the dextrion_sdk component. See the basic consumer example in examples/basic_app.

## Lifecycle contract

Register modules before calling start_all(). Module objects are not owned by ModuleManager and must outlive it. Each module declares dependency names and implements configure, start, stop, and optional health. stop must safely release resources after either successful configure or start. Calls are made from one application/control task; the manager is not thread-safe.

## Status

The lifecycle and service-context foundation is implemented. Hardware-backed service implementations and full ESP-IDF 6.1 build validation are still in progress. Do not treat Wi-Fi/MQTT/HTTP/OTA/GPIO interfaces as implemented drivers yet.
