cmake_minimum_required(VERSION 3.16)

idf_component_register(
    SRCS "src/dextrion_sdk.cpp"
    INCLUDE_DIRS "include"
    REQUIRES freertos esp_common
)
