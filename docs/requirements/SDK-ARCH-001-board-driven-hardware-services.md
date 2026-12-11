# SDK-ARCH-001 — Board-driven hardware services

**Status:** Required  
**Scope:** All Dextrion SDK consumers, including Bridge  
**Applies from:** SDK 0.12.0

## Requirement

Applications MUST NOT directly configure, read, poll, debounce, or time physical hardware controls and peripherals when the active Board Profile declares that hardware and the SDK provides a service for it.

The Board Profile is the declarative source of truth for board hardware. SDK Runtime validates the profile, initializes the corresponding hardware services, owns their drivers and lifecycle, and exposes semantic capabilities/events to applications. Applications implement product behavior only.

## Ownership boundaries

1. **Board Profile** declares physical resources and their electrical/behavioral properties: GPIO mapping, active level, pull configuration, debounce interval, supported press duration thresholds, peripheral routes and resource constraints.
2. **SDK Runtime / platform services** owns hardware initialization, GPIO access, polling/interrupt strategy, debounce, event classification, resource ownership, shutdown and error handling.
3. **Application / Bridge** subscribes to semantic SDK events and invokes product workflows. It MUST NOT know the GPIO number or electrical polarity of a declared button.
4. **Unsupported hardware** may temporarily use an application adapter only when the SDK has no matching capability. Such exceptions must be documented and moved into the SDK when the capability is added.

## Button contract

A board declares buttons by stable logical ID. The Waveshare ESP32-S3-Relay-1CH-U profile declares button ID boot with active-low input, pull-up, 60 ms debounce and a 10,000 ms long-press threshold.

The SDK ButtonService emits semantic ShortPress only after a debounced release. A long press suppresses the short-press event. If the profile marks long press as factory-reset, the SDK schedules the reset itself.

Bridge pairing waits up to 30 seconds for boot / ShortPress. It does not configure GPIO0, read the pin, implement debounce, or wait for release. Factory Reset erases the default NVS partition through the SDK reset coordinator before application services initialize NVS. Firmware, factory MAC and non-NVS hardware calibration remain untouched.

## Factory Reset safety

- The long-press threshold and reset behavior are declared in the profile, not duplicated in application code.
- The SDK writes a validated RTC no-init marker and restarts. On the next application startup, the SDK consumes the marker and erases NVS before app services open it.
- A failed erase is fatal to application startup; the application must not continue with partially reset configuration.
- Cloud-side records and historical telemetry are not deleted by a local reset.
- BOOT is sampled only after normal application startup; holding a strapping pin during reset can still select the chip ROM download mode.

## Compliance

New application code must use SDK services for every supported board-declared capability. Code review and architecture tests should reject direct GPIO driver access in application components for profile-managed devices. This requirement applies to buttons and, by extension, relays, UART, I2C, SPI, PWM, CAN/TWAI, displays, storage and network hardware as their SDK services become available.
