#!/usr/bin/env bash
# Vehicle Telemetry — scaffold based on SADD V1.0, section 8.2.
set -euo pipefail
root="${1:-VehicleTelemetry}"
if [[ $# -gt 1 || -z "$root" ]]; then
    echo "Usage: $0 [project-directory]" >&2; exit 2
fi
if [[ -e "$root" || -L "$root" ]]; then
    echo "Refusing to overwrite existing path: $root" >&2; exit 1
fi
mkdir -- "$root"
cd -- "$root"
mkdir -p include src tests docs logs
for name in CommonTypes SystemConfig SystemData Sensor SpeedSensor RadarSensor TemperatureSensor Battery FuelSensor SimulationEngine Diagnostics AdaptiveCruiseControl Logger Dashboard Vehicle; do
    printf '#pragma once\n\n// TODO: Define %s according to SADD V1.0.\n' "$name" > "include/$name.hpp"
done
for name in Sensor SpeedSensor RadarSensor TemperatureSensor Battery FuelSensor SimulationEngine Diagnostics AdaptiveCruiseControl Logger Dashboard Vehicle; do
    printf '#include "%s.hpp"\n\n// TODO: Implement %s.\n' "$name" "$name" > "src/$name.cpp"
done
cat > src/ScenarioData.hpp <<'EOT'
#pragma once

// TODO: Define deterministic constexpr scenario vectors from SADD Appendix A.
EOT
cat > src/main.cpp <<'EOT'
#include "Vehicle.hpp"
#include <iostream>

int main() {
    // TODO: Construct, initialize, run and shut down Vehicle.
    std::cout << "Vehicle Telemetry: scaffold only; implementation pending.\n";
    return 0;
}
EOT
for name in sensors diagnostics acc simulation logger dashboard integration; do
    printf '#include <iostream>\n\nint main() {\n    // TODO: Implement %s acceptance tests.\n    std::cout << "SKIP: %s tests not implemented.\\n";\n    return 77;\n}\n' "$name" "$name" > "tests/test_$name.cpp"
done
cat > CMakeLists.txt <<'EOT'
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
EOT
cat > .gitignore <<'EOT'
/build*/
/logs/*
!/logs/.gitkeep
*.o
*.a
*.log
compile_commands.json
EOT
touch logs/.gitkeep
cat > README.md <<'EOT'
# Vehicle Telemetry and Diagnostic System Simulation
C++17 / Linux user space. Scaffold based on SADD V1.0, section 8.2.

No application behavior has been implemented yet. All placeholder tests skip.

## Build
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/vehicle_telemetry
ctest --test-dir build --output-on-failure
```

## Sanitizers (after implementation)
```bash
cmake -S . -B build-sanitize -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build-sanitize
ctest --test-dir build-sanitize --output-on-failure
```

## Implementation order
1. CommonTypes, SystemConfig, SystemData (header-only).
2. Sensor and concrete sensors.
3. Diagnostics.
4. AdaptiveCruiseControl.
5. SimulationEngine and ScenarioData.
6. Logger and Dashboard.
7. Vehicle and main.
8. Integration and verification.

See docs/ for design references. Replace test placeholders with real checks and remove their skip returns. This is a software-only educational simulation, not a vehicle safety controller.
EOT
cat > docs/README.md <<'EOT'
# Design references
Place the original Vehicle_Telemetry_SRS_V2.0.docx and Vehicle_Telemetry_SADD_V1.0.docx here. The scaffold does not embed these documents.
Formal UML remains a deferred course deliverable.
EOT
cat > docs/SVTR.md <<'EOT'
# Software Verification and Test Report
Status: NOT RUN — application implementation pending.

Record test ID, requirement, procedure, expected result, actual result, and verdict.
EOT
printf '\nCreated project: %s\n' "$PWD"
printf 'Next: cmake -S . -B build && cmake --build build\n'
find . -type f | sort
