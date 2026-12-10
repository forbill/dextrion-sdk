# Architecture

DEXTRION separates generic firmware orchestration from product logic and board wiring.

## Layers
- **Core:** module lifecycle, dependency ordering, rollback and health.
- **Service Context:** explicit references to services; modules do not reach into global singletons.
- **Resource Manager:** bounded reservations against the active board's declared peripheral and memory budgets.
- **Board profile:** declarative SoC capabilities, memory capacities, electrical limits, pin reservations and onboard resources.
- **Platform services:** GPIO, Network, MQTT, HTTP, OTA, Storage and Diagnostics adapters.
- **Application modules:** device/product-specific behavior and protocol drivers.

## Resource allocation contract
1. The application selects exactly one board profile at build time.
2. It creates a ResourceManager from that profile's ResourceLimit array.
3. It injects the manager into ServiceContext.
4. Platform startup replaces the fully reserved internal-heap/PSRAM limits with live free-memory values and safety margins.
5. A module claims required resources during configure, before touching the peripheral or allocating large buffers. The claim owner must be the module's stable name.
6. A claim beyond capacity minus reserved resources is rejected.
7. ModuleManager releases a module's claims after successful stop. If stop fails, claims remain held to prevent unsafe reuse.

ResourceManager uses a fixed-size claim table and is not thread-safe. Memory claims are accounting reservations: allocations must still use the correct ESP-IDF heap capabilities and be freed normally. Exact GPIO number ownership, task stack enforcement, CPU-load policies and runtime power measurement require dedicated enforcement adapters.

Board profiles are descriptive contracts. Unknown or revision-dependent wiring must be marked unknown rather than guessed. The generic SDK core must never depend on a specific board.
