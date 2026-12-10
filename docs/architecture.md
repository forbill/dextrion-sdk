# Architecture

## Layers
Application composition -> product modules -> DEXTRION services -> ESP-IDF/platform adapters. Dependencies point downward. The SDK core has no product, inverter, cloud-vendor or board dependency.

## Lifecycle
Applications register modules with ModuleManager. Each module declares a stable name and dependency names, then implements configure/start/stop/health. The manager validates dependencies and cycles, calculates a deterministic topological order (registration order breaks ties), configures all modules, then starts them. Shutdown and rollback use reverse order. Modules are non-owning references: their lifetime must exceed the manager.

## Service context
A single ServiceContext is passed to every lifecycle callback. It contains optional service interfaces and an application-owned context pointer. Modules must not use hidden SDK global singletons. A service may be absent; modules validate the services they require during configure().

## Service boundaries
GPIO ownership, network/Wi-Fi, MQTT command dispatch, HTTP routing, OTA orchestration, namespaced storage and diagnostics are SDK service interfaces/adapters. Hardware drivers and product protocol implementations remain separate modules. Interfaces will be expanded with tested implementations in subsequent releases.

## Threading and memory
ModuleManager is intended to be called from the application/control task. It is not internally synchronized. Dynamic containers use the C++ standard library; account for heap use on constrained targets.

## Compatibility
Target baseline: ESP-IDF 6.1.x. Manifest floor is >=5.3 for dependency resolution; 6.1.x is the release validation target.
