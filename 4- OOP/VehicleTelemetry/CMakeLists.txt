cmake_minimum_required(VERSION 3.16)
project(VehicleTelemetry VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(ENABLE_SANITIZERS)
        add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address,undefined)
    endif()
endif()
add_library(vehicle_core STATIC
    src/Sensor.cpp
    src/SpeedSensor.cpp
    src/RadarSensor.cpp
    src/TemperatureSensor.cpp
    src/Battery.cpp
    src/FuelSensor.cpp
    src/SimulationEngine.cpp
    src/Diagnostics.cpp
    src/AdaptiveCruiseControl.cpp
    src/Logger.cpp
    src/Dashboard.cpp
    src/Vehicle.cpp
)
target_include_directories(vehicle_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

# Portable threading support for periodic scheduling.
find_package(Threads REQUIRED)
target_link_libraries(vehicle_core PUBLIC Threads::Threads)

add_executable(vehicle_telemetry src/main.cpp)
target_link_libraries(vehicle_telemetry PRIVATE vehicle_core)
include(CTest)
if(BUILD_TESTING)
    foreach(name sensors diagnostics acc simulation logger dashboard integration)
        add_executable(test_${name} tests/test_${name}.cpp)
        target_link_libraries(test_${name} PRIVATE vehicle_core)
        add_test(NAME ${name} COMMAND test_${name})
        set_tests_properties(${name} PROPERTIES SKIP_RETURN_CODE 77)
    endforeach()
endif()
