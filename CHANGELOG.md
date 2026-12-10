# Changelog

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
