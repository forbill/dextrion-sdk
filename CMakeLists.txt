cmake_minimum_required(VERSION 3.16)

set(DEXTRION_SDK_SOURCES
    "src/dextrion_sdk.cpp"
    "src/core/module_manager.cpp"
    "src/core/resource_manager.cpp"
    "src/core/gpio_manager.cpp"
    "src/core/pin_manager.cpp"
    "src/core/peripheral_pin_mapper.cpp"
)
set(DEXTRION_SDK_REQUIRES freertos esp_common)

# Keep the base runtime independent from the ESP-IDF GPIO driver.
if(CONFIG_DEXTRION_ENABLE_ESP_IDF_GPIO)
    list(APPEND DEXTRION_SDK_SOURCES "src/platform/esp_idf_gpio_hardware.cpp")
    idf_component_register(
        SRCS ${DEXTRION_SDK_SOURCES}
        INCLUDE_DIRS "include"
        PRIV_INCLUDE_DIRS "${IDF_PATH}/components/esp_driver_gpio/include"
        REQUIRES ${DEXTRION_SDK_REQUIRES}
        PRIV_REQUIRES esp_driver_gpio
    )
else()
    idf_component_register(
        SRCS ${DEXTRION_SDK_SOURCES}
        INCLUDE_DIRS "include"
        REQUIRES ${DEXTRION_SDK_REQUIRES}
    )
endif()
