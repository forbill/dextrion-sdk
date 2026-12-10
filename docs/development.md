# Development

## Consumer project
The repository is an ESP-IDF component package, not a standalone ESP-IDF project. A consumer declares it in a component manifest:

    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.3.0"

The complete minimal consumer project is in examples/basic_app. From that directory, use the normal ESP-IDF workflow: idf.py set-target esp32s3, then idf.py build for an ESP32-S3 target.

## Board profiles
Board profiles are opt-in, declarative headers under include/dextrion/boards. They describe the chip target, onboard resources, pin ownership and exposed expansion interfaces. A profile must never initialize hardware merely by being included. Board-specific peripheral drivers belong in adapters, not in the generic lifecycle manager.

Current profile:
- Waveshare ESP32-S3-Relay-1CH-U: docs/boards/waveshare_esp32_s3_relay_1ch_u.md

## Release quality gates
- Resolve the package from a clean Component Manager cache.
- Build examples with ESP-IDF 6.1.x for supported targets.
- Compile public headers as C++ with warnings enabled.
- Add host tests for platform-independent lifecycle logic.
- Verify deterministic dependency ordering, missing dependencies, cycles, rollback and reverse shutdown.
- Check generic SDK code for product- and vendor-specific dependencies.

## Coding rules
- Keep board pin maps and peripheral wiring out of generic services.
- Avoid global singletons; inject services through ServiceContext.
- Declare module dependencies explicitly by stable module name.
- Keep service interfaces hardware-independent; place ESP-IDF implementations in adapters.
- Never let the core depend on application/product modules.
