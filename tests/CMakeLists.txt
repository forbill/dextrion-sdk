cmake_minimum_required(VERSION 3.16)
project(dextrion_host_tests LANGUAGES CXX)
enable_testing()
add_executable(resource_manager_test resource_manager_test.cpp ../src/core/resource_manager.cpp)
target_include_directories(resource_manager_test PRIVATE ../include)
target_compile_features(resource_manager_test PRIVATE cxx_std_17)
add_test(NAME resource_manager_test COMMAND resource_manager_test)
add_executable(lifecycle_resource_test
    lifecycle_resource_test.cpp
    ../src/core/resource_manager.cpp
    ../src/core/module_manager.cpp
)
target_include_directories(lifecycle_resource_test PRIVATE ../include)
target_compile_features(lifecycle_resource_test PRIVATE cxx_std_17)
add_test(NAME lifecycle_resource_test COMMAND lifecycle_resource_test)
add_executable(board_profile_test board_profile_test.cpp ../src/core/resource_manager.cpp)
target_include_directories(board_profile_test PRIVATE ../include)
target_compile_features(board_profile_test PRIVATE cxx_std_17)
add_test(NAME board_profile_test COMMAND board_profile_test)
