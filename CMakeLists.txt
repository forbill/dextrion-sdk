cmake_minimum_required(VERSION 3.16)
idf_component_register(
    SRCS
        "src/dextrion_sdk.cpp"
        "src/core/module_manager.cpp"
        "src/core/resource_manager.cpp"
        "src/core/gpio_manager.cpp"
    INCLUDE_DIRS "include"
    REQUIRES freertos esp_common
)
