## 0.12.0
- Add typed logical button declarations to BoardProfile.
- Add SDK ButtonService for GPIO ownership, debounce, short/long press events and profile-driven factory reset.
- Add SDK FactoryResetService to apply reset markers before application NVS services start.
- Define SDK-ARCH-001 board-driven hardware service requirement.

## 0.11.2
- Add hardware-independent PhysicalButtonGate for bounded, debounced local-button confirmation before pairing.

# Changelog

## 0.11.1
- Added bounded device enumeration via CommandRegistry::get_devices().
## 0.11.0
- Added discoverable command metadata through CommandRegistry::get_methods().
- Added Action/Read method kinds and descriptions; relay metadata is on/off/toggle/state.
- Added generic handler metadata registration with static-lifetime, allocation-free views.
## 0.10.0
- Added a shared fixed-capacity CommandRegistry for logical device commands.
- Added relay commands on/off/toggle/state with a typed commanded-state result; state is read-only.
- Exposed the registry through ServiceContext for shared use by modules and transport adapters.

\n\n## 0.9.0\n- Added explicit peripheral signal routes to BoardProfile and validation of route targets.\n- Added transactional UART, I2C and SPI pin/controller reservations through PeripheralPinMapper.\n- Added platform-neutral UART/I2C/SPI service contracts and ServiceContext references.\n- Kept Waveshare external peripheral routes unassigned until verified.\n\n## 0.8.0\n- Added shared PinManager as the single runtime authority for physical GPIO ownership.\n- Added PinFunction claims for GPIO and peripheral signal roles.\n- Routed GpioManager claims through PinManager; failed hardware configuration rolls back its claim.\n- Added ServiceContext::pins and lifecycle cleanup for peripheral pin claims after successful module shutdown.\n- Kept peripheral controller budgets separate from physical pin ownership.

## 0.7.0
- Added IGpioHardware abstraction and ESP-IDF 6.x GPIO adapter using esp_driver_gpio.
- Replaced reservation-only GPIO claims with actual input/output configuration.
- Made output initial level explicit and mandatory; added input pull selection.
- Preload output latch before enabling output mode.
- Reset released pins to input with pulls and interrupts disabled.
- Preserve GPIO ownership when hardware reset fails; do not retain phantom claims after configuration failure.
- Added host tests for hardware behavior through a fake implementation.

## 0.6.0
- Added profile-aware GpioManager with exclusive physical pin ownership.
- Only explicitly allocatable user pins can be claimed.
- Added GPIO claim release to successful module shutdown and startup rollback.
- Failed module shutdown retains GPIO reservations.
- Added GPIO manager host tests and lifecycle integration coverage.

## 0.5.0
- Added one IBoardProfile/BoardProfileBuilder contract for built-in and custom hardware.
- Added fixed-size normalized BoardProfile and common validation.
- Added direct ResourceManager construction from BoardProfile.
- Migrated the Waveshare ESP32-S3-Relay-1CH-U profile to the common contract.
- Added custom-profile and invalid-profile host tests.

## 0.4.0
- Added bounded ResourceManager claims and runtime memory budgets.
- Added Waveshare ESP32-S3-Relay-1CH-U profile and lifecycle resource release.
