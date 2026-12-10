# Changelog

## 0.4.0
- Add profile-driven ResourceManager with fixed-capacity claim records and reserved resource budgets.
- Expose resource claims through ServiceContext and automatically release module-owned claims after successful stop/rollback.
- Retain resource claims when module shutdown fails, preventing unsafe resource reuse.
- Add runtime internal-heap and PSRAM budget updates with safety reserves.
- Add ESP32-S3-Relay-1CH-U CPU, memory, peripheral, power and pin-resource profile.
- Restrict GPIO allocation to the two user pins confirmed by the Waveshare interface description.
- Add host tests for resource exhaustion, lifecycle cleanup and board budgets.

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
