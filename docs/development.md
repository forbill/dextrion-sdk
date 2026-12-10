# Development

## Consumer project
The repository is an ESP-IDF component package, not a standalone ESP-IDF project. A consumer declares it in a component manifest:

    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.4.0"

The complete minimal consumer project is in examples/basic_app. From that directory, use the normal ESP-IDF workflow: idf.py set-target esp32s3, then idf.py build.

## Board profiles and resource budgets
Select one board profile at build time. Create a ResourceManager from its kResourceLimits and inject it as ServiceContext::resources. A module must claim its resources during configure using its own module name as owner. ModuleManager automatically releases that module's claims after stop and during startup rollback.

ResourceManager enforces peripheral counts, not exact GPIO identities or live memory. GPIO pin ownership, free-heap/PSRAM allocation, task stack limits and power-current accounting need dedicated runtime services. ResourceManager is fixed-capacity and not thread-safe.

Current profile:
- Waveshare ESP32-S3-Relay-1CH-U: docs/boards/waveshare_esp32_s3_relay_1ch_u.md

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
