# Waveshare ESP32-S3-Relay-1CH-U

## Profile
Header: `dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp`  
Namespace: `dextrion::boards::waveshare::esp32_s3_relay_1ch_u`  
ESP-IDF target: `esp32s3`

The U variant uses an external SMA antenna. The board is based on ESP32-S3R8 and has 16 MB flash. This profile is declarative: including it does not initialize hardware or change pin modes.

## On-board resources

| Function | GPIO / setting |
|---|---|
| Relay channel 1 | GPIO47 |
| RS485 TX / RX / direction | GPIO17 / GPIO18 / GPIO21 |
| RTC PCF85063 SCL / SDA / INT | GPIO38 / GPIO39 / GPIO40 |
| RTC I2C address | 0x51 |
| SH1.0 expansion GPIO | GPIO1, GPIO2 |
| 20-pin expansion header GPIO | GPIO3–GPIO14 |
| USB D- / D+ | GPIO19 / GPIO20 |
| UART0 TX / RX | GPIO43 / GPIO44 |
| BOOT button | GPIO0 |
| Internal board connections | GPIO33–GPIO37 |

The expansion header also carries 3.3 V, 5 V and GND. Consult Waveshare's pinout before wiring.

## Power and relay
- Board supply input: 5 V DC only.
- Published relay contact rating: up to 10 A at 250 V AC or 30 V DC. Actual load must respect relay, PCB, terminal, enclosure and installation ratings.
- Relay active polarity is intentionally unspecified. Verify it against the exact board revision before automatic switching.
- Mains installation/service requires power isolation and qualified personnel.

## GPIO allocation
Reserve GPIO17/18/21 for onboard RS485, GPIO38/39/40 for RTC, GPIO19/20 for native USB, GPIO43/44 for UART0, GPIO47 for relay, GPIO33–37 for board-internal connections. GPIO0 is a boot-strapping pin and should not be casually repurposed.

The future DEXTRION GPIO Manager should consume this profile as its initial reservation map. Until that manager exists, applications must honor the reservations themselves.

## ESP-IDF
Run `idf.py set-target esp32s3`, then build the example in `examples/waveshare_esp32_s3_relay_1ch_u`. The example selects the profile without energizing the relay.

Flash/PSRAM sdkconfig values remain subject to validation with ESP-IDF 6.1.x and the exact module revision.

## References
- [Waveshare product page](https://www.waveshare.com/esp32-s3-relay-1ch.htm)
- [Waveshare wiki](https://www.waveshare.com/wiki/ESP32-S3-Relay-1CH)
- [Waveshare schematic](https://files.waveshare.com/wiki/ESP32-S3-Relay-1CH/ESP32-S3-Relay-1CH-schematic.pdf)
