# Waveshare ESP32-S3-Relay-1CH-U

## Profile
Header: `dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp`  
Namespace: `dextrion::boards::waveshare::esp32_s3_relay_1ch_u`  
ESP-IDF target: `esp32s3`

The U version uses the external SMA antenna. The default controller configuration is ESP32-S3R8 with 16 MB flash and 8 MB PSRAM. Confirm the fitted module marking on customized board batches.

## SoC and memory limits

| Resource | Hardware capacity |
|---|---:|
| CPU | 2 × Xtensa LX7 cores |
| Maximum CPU clock | 240 MHz |
| Internal SRAM | 512 KiB |
| RTC SRAM | 16 KiB |
| External PSRAM | 8 MiB |
| Flash | 16 MiB |
| Programmable GPIOs | 45 silicon GPIOs (not all are exposed) |

These are hardware capacities, not free application budgets. ESP-IDF, Wi-Fi/BLE, stacks, drivers, caches and application data consume memory. The profile therefore starts internal-heap and PSRAM budgets fully reserved. During platform startup, query live free memory and call `ResourceManager::update_limit` with the free amount and a safety reserve. The example uses 16 KiB internal and 32 KiB PSRAM safety margins. Every module must claim memory budget before allocating large buffers.

## Peripheral resource budget

| Resource | Silicon capacity | Allocatable by this profile | Reserved / unavailable |
|---|---:|---:|---:|
| GPIO | 45 | 2 | 43; only confirmed user GPIO1/GPIO2 are exposed |
| UART controllers | 3 | 2 | 1 for onboard RS485; UART0 may be reserved by console config |
| I²C controllers | 2 | 1 | 1 for onboard RTC |
| General-purpose SPI controllers | 2 | 0 | No complete external SPI pin set verified |
| LEDC PWM channels | 8 | 2 | Limited by the two confirmed user GPIOs |
| MCPWM units | 2 | 0 | No verified external MCPWM pin set |
| TWAI/CAN controllers | 1 | 0 | No onboard CAN transceiver or verified CAN pin pair |
| I²S ports | 2 | 0 | No verified external I²S pin set |
| ADC units | 2 | 1 | Conservative allowance; exact ADC pin use must be validated |
| 3.3 V current budget | 2,000 mA regulator ceiling | 0 mA | Fully reserved until board idle/load current is measured |

These are conservative board-level allocations, not just SoC peripheral counts. GPIO and peripheral resources can share pins through the GPIO matrix; the dedicated GPIO Manager must prevent conflicting simultaneous assignments. Unverified routing is not exposed as allocatable.

## Board-level resources and pin ownership

| Function | GPIO / setting | SDK treatment |
|---|---|---|
| Relay CH1 | GPIO47 | Reserved; one normally-open relay channel |
| RS485 TX / RX / DE | GPIO17 / GPIO18 / GPIO21 | Reserved; UART1 |
| RTC PCF85063 SCL / SDA / INT | GPIO38 / GPIO39 / GPIO40 | Reserved; I²C address 0x51 |
| USB D- / D+ | GPIO19 / GPIO20 | Reserved for native USB |
| BOOT button / strapping | GPIO0 | Reserved |
| Internal board connections | GPIO33–GPIO37 | Reserved |
| SH1.0 user GPIO | GPIO1, GPIO2 | Exposed; allocatable subject to pin manager |
| Antenna | External SMA | U-version RF path |

Do not assume GPIO3–GPIO14 are routed to an expansion connector. The profile only marks GPIO1 and GPIO2 as confirmed user GPIOs from the Waveshare interface description.

## Power and electrical limits
- Board input: 5 V DC.
- Published 3.3 V regulator rating: up to 2 A. This is the regulator's absolute rating, not a promise that 2 A is available to external modules. The current budget is locked at 0 mA until the board's own consumption is measured.
- Relay contacts: normally-open contact, up to 10 A at 250 V AC or 30 V DC according to Waveshare. Respect load type, inrush, PCB/terminal and enclosure limits.
- Relay active logic level is not assumed by the SDK profile and must be confirmed on the exact hardware revision.
- RS485 is galvanically isolated; onboard 120 Ω termination is optional/jumper-controlled.
- Mains wiring and service require isolation and qualified personnel.

## Enforcement model
The board profile supplies `kResourceLimits`. Construct `dextrion::ResourceManager` with that array and pass it through `ServiceContext::resources`. Modules claim resources before initializing drivers. The module name (`IModule::name()`) is the owner key; ModuleManager releases claims after successful stop and startup rollback. If stop fails, claims remain held to prevent unsafe reuse.

The ResourceManager enforces declared peripheral counts and runtime memory reservations. Memory claims are accounting limits, not an allocator: use ESP-IDF heap capabilities and free memory normally. Exact GPIO-number ownership and pin multiplexing, task stack enforcement, CPU-load policies and runtime power measurement require dedicated services.

## ESP-IDF
Run `idf.py set-target esp32s3`, then build `examples/waveshare_esp32_s3_relay_1ch_u`. The example reads live internal/PSRAM heap, applies safety margins, logs the resource budget and demonstrates a bounded LEDC claim. It deliberately does not energize the relay.

## References
- [Waveshare product page and board specifications](https://www.waveshare.com/esp32-s3-relay-1ch.htm)
- [Waveshare wiki and interface description](https://www.waveshare.com/wiki/ESP32-S3-Relay-1CH)
- [Waveshare schematic and GPIO assignment table](https://files.waveshare.com/wiki/ESP32-S3-Relay-1CH/ESP32-S3-Relay-1CH-schematic.pdf)
- [Espressif ESP32-S3 datasheet](https://documentation.espressif.com/esp32_s3_datasheet_en.pdf)
