# Development

## Add to an ESP-IDF project
Add the following dependency to the consuming component manifest:

    dependencies:
      dextrion_sdk:
        git: https://github.com/forbill/dextrion-sdk.git
        version: "^0.1.0"

Run the normal ESP-IDF build so Component Manager resolves dependencies.

## Local build
This repository is an ESP-IDF component, not a standalone ESP-IDF project. Build it through a consuming project or a future example project.

## Quality gates
- Build with the documented ESP-IDF baseline.
- Compile public headers in C++ projects with warnings enabled.
- Add host tests for platform-independent logic.
- Verify dependency resolution from a clean managed-components directory.
- Check generic SDK code for product- and vendor-specific dependencies.
