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

These are hardware capacities, not free application budgets. ESP-IDF, Wi-Fi/BLE, stacks, drivers, caches and application data consume memory. Runtime code must check free internal heap and PSRAM before large allocations.

## Peripheral resource budget

| Resource | SoC capacity | Reserved on this board |
|---|---:|---:|
| GPIO | 45 | 15 board/system pins |
| UART controllers | 3 | 1 for onboard RS485 |
| I²C controllers | 2 | 1 for onboard RTC |
| General-purpose SPI controllers | 2 | 0 |
| LEDC PWM channels | 8 | 0 |
| MCPWM units | 2 | 0 |
| TWAI/CAN controllers | 1 | 0 |
| I²S ports | 2 | 0 |
| ADC units | 2 | 0 |

The ResourceManager computes allocatable capacity as total minus reserved. GPIO count is only a silicon-wide budget; the future GPIO Manager must additionally validate exact pin ownership and whether a pin is physically routed to a connector. UART0 may also need to be reserved when the selected ESP-IDF console configuration uses it.

## Board-level resources and pin ownership

| Function | GPIO / setting | SDK treatment |
|---|---|---|
| Relay CH1 | GPIO47 | Reserved; one relay channel |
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
- Published 3.3 V regulator rating: up to 2 A. This is the regulator's absolute rating, not a promise that 2 A is available to external modules; the board's own consumption and thermal conditions must be deducted.
- Relay contacts: normally-open contact, up to 10 A at 250 V AC or 30 V DC according to Waveshare. Respect load type, inrush, PCB/terminal and enclosure limits.
- Relay active logic level is not assumed by the SDK profile and must be confirmed on the exact hardware revision.
- RS485 is galvanically isolated; onboard 120 Ω termination is optional/jumper-controlled.
- Mains wiring and service require isolation and qualified personnel.

## Enforcement model

The board profile supplies `kResourceLimits`. Construct `dextrion::ResourceManager` with that array and pass it through `ServiceContext::resources`. Modules must claim a resource before initializing its driver and release claims on stop. Over-budget requests are rejected.

The current ResourceManager enforces peripheral quantities. Exact GPIO number ownership, live heap/PSRAM allocation checks, task stack budgets and power-current accounting are separate enforcement layers and must not be inferred from the static resource counts.

## ESP-IDF
Run `idf.py set-target esp32s3`, then build `examples/waveshare_esp32_s3_relay_1ch_u`. The example logs the hardware budget and demonstrates a bounded LEDC resource claim. It deliberately does not energize the relay.

## References
- [Waveshare product page and board specifications](https://www.waveshare.com/esp32-s3-relay-1ch.htm)
- [Waveshare wiki and interface description](https://www.waveshare.com/wiki/ESP32-S3-Relay-1CH)
- [Waveshare schematic and GPIO assignment table](https://files.waveshare.com/wiki/ESP32-S3-Relay-1CH/ESP32-S3-Relay-1CH-schematic.pdf)
- [Espressif ESP32-S3 datasheet](https://documentation.espressif.com/esp32_s3_datasheet_en.pdf)
