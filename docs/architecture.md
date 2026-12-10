# Architecture

DEXTRION separates generic firmware orchestration from product logic and board wiring.

## Layers
- **Core:** module lifecycle, dependency ordering, rollback and health.
- **Service Context:** explicit references to services; modules do not reach into global singletons.
- **Resource Manager:** bounded reservations against the active board's declared peripheral budget.
- **Board profile:** declarative SoC capabilities, memory capacities, electrical limits, pin reservations and onboard resources.
- **Platform services:** GPIO, Network, MQTT, HTTP, OTA, Storage and Diagnostics adapters.
- **Application modules:** device/product-specific behavior and protocol drivers.

## Resource allocation contract
1. The application selects exactly one board profile at build time.
2. It creates a ResourceManager from that profile's ResourceLimit array.
3. It injects the manager into ServiceContext.
4. A module claims required resources during configure, before touching the peripheral.
5. On configure/start failure or stop, the module releases its claims.
6. A claim beyond capacity minus reserved resources is rejected.

ResourceManager currently enforces peripheral counts with a fixed claim table. It is not thread-safe. Exact GPIO pin ownership, runtime heap/PSRAM checks, CPU load policies and power budgets require dedicated enforcement adapters.

Board profiles are descriptive contracts. Unknown or revision-dependent wiring must be marked unknown rather than guessed. The generic SDK core must never depend on a specific board.
