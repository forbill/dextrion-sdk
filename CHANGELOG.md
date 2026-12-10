# Changelog

## 0.4.0
- Add profile-driven ResourceManager with bounded claim table and resource budgets.
- Expose resource service through ServiceContext.
- Add ESP32-S3-Relay-1CH-U silicon memory, CPU and peripheral capability data.
- Correct the Waveshare profile to list only confirmed connector GPIOs and onboard pin assignments.
- Add a resource-claim demonstration to the board example.

## 0.3.0
- Add Waveshare ESP32-S3-Relay-1CH-U board profile and pin/resource map.
- Add an ESP-IDF example that selects the board profile without energizing the relay.
- Document GPIO reservations, onboard RS485, RTC, USB and relay resources.

## 0.2.0
- Implement dependency-aware module lifecycle manager.
- Add explicit service context and service interfaces.
- Add a minimal ESP-IDF consumer example using Component Manager.
- Document startup, rollback, shutdown and ownership contracts.

## 0.1.0
- Initialize the DEXTRION SDK component package.
- Add the first public SDK identity API.
- Document architecture, service boundaries and development workflow.
