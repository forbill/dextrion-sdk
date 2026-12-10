# Architecture

DEXTRION separates generic firmware orchestration from product logic and board wiring.

## Layers
- **Core:** module lifecycle, dependency ordering, rollback and health.
- **Service Context:** explicit references to services; modules do not reach into global singletons.
- **Resource Manager:** bounded reservations against the active board's declared peripheral and memory budgets.
- **Board profile:** a normalized, fixed-size description built through one `IBoardProfile` / `BoardProfileBuilder` contract. Built-in and custom boards use identical validation and resource-manager paths.
- **Platform services:** GPIO, Network, MQTT, HTTP, OTA, Storage and Diagnostics adapters.
- **Application modules:** device/product-specific behavior and protocol drivers.

## Board profile contract
1. A built-in board class or application-defined custom class implements `IBoardProfile::configure(BoardProfileBuilder&)`.
2. The builder sets identity, SoC capabilities, memory, electrical limits, pin routing/roles and resource budgets through the same methods.
3. `load_board_profile()` validates and produces a normalized `BoardProfile`; invalid profiles must stop startup.
4. `ResourceManager` is constructed directly from that normalized object. No SDK subsystem branches on whether the profile is built-in or custom.
5. Board revisions may derive from a built-in profile and override scalar/resource settings. Pin maps are explicit; duplicate pin definitions are rejected.

## GPIO ownership contract
1. Create GpioManager from the normalized board profile and inject it as ServiceContext::gpio.
2. A module claims a physical pin during configure() with claim(gpio, mode, module.name()).
3. Only pins explicitly marked allocatable with PinRole::User are claimable. Onboard, USB, boot-strapping, debug, reserved and undeclared pins are rejected.
4. A physical GPIO can have only one owner. A claim records the requested mode; platform-specific adapters remain responsible for applying electrical configuration to hardware.
5. After successful module stop(), ModuleManager releases that module's GPIO claims and generic resource claims. If stop() fails, both remain held.

GpioManager uses a fixed claim table and is not thread-safe. Claims/releases must be serialized by the application control task or protected externally. The normalized board profile is copied into the manager.

## Resource allocation contract
1. The application selects exactly one board profile at build time.
2. It creates a ResourceManager directly from the normalized BoardProfile.
3. It injects the manager into ServiceContext.
4. Platform startup replaces the fully reserved internal-heap/PSRAM limits with live free-memory values and safety margins.
5. A module claims required resources during configure, before touching the peripheral or allocating large buffers. The claim owner must be the module's stable name.
6. A claim beyond capacity minus reserved resources is rejected.
7. ModuleManager releases a module's claims after successful stop. If stop fails, claims remain held to prevent unsafe reuse.

ResourceManager uses a fixed-size claim table and is not thread-safe. Memory claims are accounting reservations: allocations must still use the correct ESP-IDF heap capabilities and be freed normally. Exact GPIO number ownership, task stack enforcement, CPU-load policies and runtime power measurement require dedicated enforcement adapters.

Board profiles are descriptive contracts. Unknown or revision-dependent wiring must be marked unknown rather than guessed. The generic SDK core must never depend on a specific board.
