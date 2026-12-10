# Tests

Lifecycle test coverage to add before 1.0:
- registration validation and duplicate names;
- missing dependency and dependency cycle detection;
- deterministic topological ordering;
- configure/start sequencing;
- rollback after configure/start failures;
- reverse dependency shutdown;
- health/state reporting.

Hardware integration tests must document the board, wiring, ESP-IDF version and expected serial/log output.
