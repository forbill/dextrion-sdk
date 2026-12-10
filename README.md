# DEXTRION SDK

A reusable, modular C++ SDK for ESP-IDF-based IoT devices.

## Status

Initial repository scaffold is being established. The baseline target is ESP-IDF 6.1 with ESP-IDF Component Manager.

## Design goals

- Hardware and product independent core; no SolarLogger- or vendor-specific dependencies.
- Explicit module lifecycle and shared service context.
- Centralized platform services for GPIO, networking, MQTT, HTTP, OTA, storage and diagnostics.
- Components that can be independently versioned and consumed through the ESP-IDF Component Manager.
- Host-testable logic where practical, with hardware integration isolated behind interfaces.

## Repository layout

See `docs/architecture.md` and the component directories for the initial architecture.

## Compatibility

- ESP-IDF: 6.1.x
- Language: C++ (with C-compatible public entry points only where needed)
- Dependency management: ESP-IDF Component Manager

## License

TBD. No license has been granted yet; all rights are reserved by default.