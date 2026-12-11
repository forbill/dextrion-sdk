cmake_minimum_required(VERSION 3.16)

set(DEXTRION_SDK_SOURCES
    "src/dextrion_sdk.cpp"
    "src/core/module_manager.cpp"
    "src/core/resource_manager.cpp"
    "src/core/gpio_manager.cpp"
    "src/core/pin_manager.cpp"
    "src/core/peripheral_pin_mapper.cpp"
    "src/services/button_service.cpp"
    "src/services/system_metrics_service.cpp"
)
set(DEXTRION_SDK_REQUIRES freertos esp_common esp_timer nvs_flash esp_system heap esp_driver_gpio)

# ButtonService is a platform service and owns the ESP-IDF GPIO adapter.
if(CONFIG_DEXTRION_ENABLE_ESP_IDF_GPIO)
    list(APPEND DEXTRION_SDK_SOURCES "src/platform/esp_idf_gpio_hardware.cpp")
    idf_component_register(
        SRCS ${DEXTRION_SDK_SOURCES}
        INCLUDE_DIRS "include"
        REQUIRES ${DEXTRION_SDK_REQUIRES}
    )
else()
    idf_component_register(
        SRCS ${DEXTRION_SDK_SOURCES}
        INCLUDE_DIRS "include"
        REQUIRES ${DEXTRION_SDK_REQUIRES}
    )
endif()
