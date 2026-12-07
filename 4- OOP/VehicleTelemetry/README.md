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
