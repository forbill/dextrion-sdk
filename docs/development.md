# Development

## Consumer project
The repository is an ESP-IDF component package, not a standalone ESP-IDF project. A consumer declares it in a component manifest:

    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.2.0"

The complete minimal consumer project is in examples/basic_app. From that directory, use the normal ESP-IDF workflow: idf.py set-target esp32, then idf.py build.

## Release quality gates
- Resolve the package from a clean Component Manager cache.
- Build the example with ESP-IDF 6.1.x for supported targets.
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
