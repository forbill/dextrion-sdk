# Architecture

## Scope
DEXTRION SDK is a reusable platform layer for ESP-IDF IoT firmware. Product logic, device protocols and cloud-specific behavior belong in application modules, not in the SDK core.

## Layers
1. Application — product behavior and composition.
2. Modules — independently startable features and device integrations.
3. SDK services — lifecycle, service context, eventing, GPIO ownership, networking, MQTT, HTTP, OTA, storage and diagnostics.
4. Platform adapters — ESP-IDF and board-specific implementations.

Dependencies point downward. The core must not depend on a product module.

## Module lifecycle
The planned lifecycle is register, configure, start, stop and health. Startup ordering is dependency-driven, deterministic and observable. A module must not start before declared dependencies are ready. Shutdown runs in reverse dependency order.

## Service context
Modules receive a scoped service context instead of reaching into global singletons. The context exposes only SDK-owned service interfaces required by that module.

## Service boundaries
- GPIO: centralized pin ownership and capability checks.
- Network: connectivity state and reconnect policy.
- MQTT: connection, subscriptions, publishing, command dispatch and diagnostics.
- HTTP: server lifecycle and route registration.
- OTA: update orchestration, validation, timeout and service recovery.
- Storage: namespaced persistent settings and schema versioning.
- Diagnostics: structured logs, metrics, health and resource snapshots.

## Component Manager packaging
The repository is an ESP-IDF Component Manager component. Its public dependency contract is declared in idf_component.yml. Keep third-party dependencies explicit and versioned. Do not vendor ESP-IDF.

## Compatibility
The initial tested baseline is ESP-IDF 6.1.x. Public APIs should avoid exposing ESP-IDF implementation details unless explicitly part of an adapter. The manifest declares a broad IDF floor for dependency resolution; 6.1.x remains the validation target.

## Non-goals
- No SolarLogger-specific behavior.
- No Deye, Solarman or inverter protocol implementation in SDK core.
- No board pin assignments in generic services.
- No product-specific cloud schemas or credentials.
