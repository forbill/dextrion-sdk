# Architecture

DEXTRION separates generic firmware orchestration from product logic and board wiring.

## Layers
- **Core:** module lifecycle, dependency ordering, rollback and health.
- **Service Context:** explicit references to services; modules do not reach into global singletons.
- **Resource Manager:** bounded reservations against the active board's declared peripheral and memory budgets.
- **Board profile:** a normalized, fixed-size description built through one IBoardProfile / BoardProfileBuilder contract.
- **Platform services:** GPIO, Network, MQTT, HTTP, OTA, Storage and Diagnostics adapters.
- **Application modules:** device/product-specific behavior and protocol drivers.

## Physical pin ownership
1. Construct exactly one PinManager from the normalized board profile and inject it as ServiceContext::pins. GPIO and every peripheral service must share this instance.
2. PinManager is the sole runtime authority for application/module GPIO ownership. Privileged SDK board services may own profile-declared, non-allocatable system pins (such as BOOT) through their dedicated service; those pins remain unavailable to application modules. GPIO, UART, I2C, SPI, PWM, TWAI, I2S and other peripheral services claim pins with a PinFunction and module owner. Duplicate claims return PinAlreadyClaimed; requests are never silently ignored.
3. Peripheral controller capacity (for example UART instances) is reserved separately through ResourceManager. Controller availability and physical pin ownership are independent checks.
4. After successful module stop, ModuleManager releases remaining owner claims. If module stop or GPIO hardware reset fails, claims remain held.

PeripheralPinMapper validates complete UART TX/RX, I2C SDA/SCL and SPI MOSI/MISO/CLK/CS routes against BoardProfile, then reserves the corresponding controller budget. Pin claims are transactional: a partial pin-set failure rolls back prior pins and the controller reservation. Each module may hold one claim of each bus type through this mapper.

`IUartService`, `II2cService` and `ISpiService` define platform adapter contracts. They do not yet provide ESP-IDF hardware implementations.

## GPIO ownership and hardware contract
1. Construct GpioManager with the shared PinManager and an IGpioHardware implementation; inject it as ServiceContext::gpio.
2. Modules configure a pin during configure() using configure_input(gpio, pull, module.name()) or configure_output(gpio, initial_level, module.name()).
3. Output initial level is mandatory. The API intentionally has no default.
4. Only pins explicitly marked allocatable with PinRole::User are accepted.
5. One physical GPIO has one owner. Duplicate claims return PinAlreadyClaimed; configuration errors are returned and do not leave a phantom claim.
6. On successful module stop(), owned pins are reset to input with pulls and interrupts disabled, then ownership is released. If reset fails, ownership remains held. If module stop() fails, ownership remains held.
7. ESP-IDF implementation lives in a platform adapter and uses esp_driver_gpio; generic manager and hardware interface do not include ESP-IDF headers.

PinManager and GpioManager use fixed-size tables and are not thread-safe. Claims/releases must be serialized by the application control task or protected externally.

## Resource allocation contract
1. The application selects one board profile and normalizes it.
2. It creates a ResourceManager from that BoardProfile and injects it into ServiceContext.
3. Platform startup updates fully reserved heap limits from live free-memory values and safety margins.
4. Modules claim resources during configure(), before touching peripherals or allocating large buffers.
5. A claim beyond capacity minus reserved resources is rejected.
6. ModuleManager releases claims after successful stop. If stop fails, claims remain held.

ResourceManager uses a fixed-size claim table and is not thread-safe. Memory claims are accounting reservations, not allocators. Board profiles are descriptive contracts; unknown or revision-dependent wiring must be marked unknown rather than guessed. The generic SDK core must never depend on an application/product module.

## Board-driven services (SDK-ARCH-001)

Board profiles declare logical hardware devices such as buttons. SDK services own all physical access, initialization, debounce, event classification and lifecycle. Applications consume semantic events and implement application behavior only. Direct GPIO access from an application for a profile-declared, SDK-supported device is prohibited. See docs/requirements/SDK-ARCH-001-board-driven-hardware-services.md.


BoardRuntime is the application-facing entry point for profile-driven board services. It starts and owns the SDK services declared by the normalized BoardProfile. Application code receives service APIs and semantic events; it does not initialize individual hardware drivers.
