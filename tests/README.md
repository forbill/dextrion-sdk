# Tests

## Host tests

The platform-independent core can be tested without ESP-IDF:

    cmake -S tests -B build-tests
    cmake --build build-tests
    ctest --test-dir build-tests --output-on-failure

Tests cover:
- available-capacity calculation and over-budget rejection;
- owner-based resource release;
- fully reserved 3.3 V current budget;
- automatic release after successful module cleanup and startup rollback;
- retaining resource claims when a module's stop operation fails.

ESP-IDF integration and hardware validation remain separate release gates.
