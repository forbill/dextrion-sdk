cmake_minimum_required(VERSION 3.16)
idf_component_register(
    SRCS
        "src/dextrion_sdk.cpp"
        "src/core/module_manager.cpp"
        "src/core/resource_manager.cpp"
        "src/core/gpio_manager.cpp"
        "src/core/pin_manager.cpp"
        "src/core/peripheral_pin_mapper.cpp"
        "src/platform/esp_idf_gpio_hardware.cpp"
    INCLUDE_DIRS "include"
    REQUIRES freertos esp_common esp_driver_gpio
)
