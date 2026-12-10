# Component boundaries

The SDK is initially published as one Component Manager package. Logical services planned as internal modules are core/lifecycle, GPIO, network, MQTT, HTTP, OTA, storage, diagnostics, device identity and capability registry.

Do not create empty ESP-IDF components merely to reserve names. Promote a boundary to a component when it has a usable public API and independent tests.
