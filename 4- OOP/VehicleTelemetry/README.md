# Vehicle Telemetry and Diagnostic System Simulation

**Version:** 1.0.0 · **Language:** C++17 · **Target:** Linux user space  
**Author:** Mohamed Aldreamly  
**Academic context:** Embedded Linux Online Diploma — Modern C++ / OOP Project

## Overview

A modular, deterministic vehicle telemetry simulation demonstrating object-oriented design, sensor validation, diagnostic classification, corrective control arbitration, structured logging, and terminal visualization.

The application processes 64 predefined telemetry samples across five independent scenarios. It is a software-only educational simulation: it does not connect to vehicle hardware, implement physical vehicle dynamics, or provide a certified automotive safety controller.

## Features

- Five sensor objects processing six telemetry signals: speed, radar distance, engine temperature, battery charge, battery temperature, and fuel level.
- Measurement validation with explicit `Valid`, `Invalid`, and `Unavailable` states.
- Four diagnostic severity levels: `Normal`, `Warning`, `Error`, and `Critical`.
- Adaptive Cruise Control (ACC) corrective-action policy with priority arbitration and emergency protection latching.
- Deterministic scenario progression and nominal one-second execution period.
- Singleton logger with a 50-event circular FIFO buffer, append-mode file output, retry handling, and dropped-event accounting.
- Terminal dashboard designed to present telemetry, diagnostics, control state, logging health, and a 20-sample history per signal.
- CMake build configuration and CTest integration for unit and integration tests.

## Architecture

The system follows a **single-threaded modular monolithic architecture**. `Vehicle` owns the centralized data and processing components and coordinates their execution. Components borrow narrowly scoped data references instead of accessing shared mutable global state. The logger is a shared singleton.

```mermaid
flowchart TD
    V[Vehicle — System Coordinator]
    D[SystemData — Configuration and Runtime Data]
    S[SimulationEngine]
    P[Sensor Subsystem]
    G[Diagnostics]
    A[AdaptiveCruiseControl]
    L[Logger Singleton]
    T[Dashboard]
    V --> D
    V --> S
    V --> P
    V --> G
    V --> A
    V --> L
    V --> T
    S -. Raw telemetry .-> D
    D -. Raw and processed readings .-> P
    D -. Processed readings .-> G
    D -. Diagnostic report and speed .-> A
    D -. Read-only runtime data .-> T
    L --> F[Log file]
```

| Component | Responsibility |
|---|---|
| `SystemData` | Owns configuration and centralized runtime data. |
| `SimulationEngine` | Publishes one predefined raw sample per cycle. |
| `Sensor` | Abstract interface and shared measurement-validation logic. |
| `SpeedSensor`, `RadarSensor`, `TemperatureSensor`, `Battery`, `FuelSensor` | Validate individual telemetry signals. Battery processes two signals. |
| `Diagnostics` | Classifies valid measurements using configurable thresholds. |
| `AdaptiveCruiseControl` | Selects corrective actions and manages protection state. |
| `Logger` | Buffers events and persists them to a file. |
| `Dashboard` | Presents runtime information and recent telemetry history. |
| `Vehicle` | Owns components, injects dependencies, schedules cycles and manages lifecycle. |
| `main` | Application entry point, exception handling and exit status. |

### Execution pipeline

```text
Initialize → Read sample → Handle scenario boundary → Validate sensors
           → Evaluate diagnostics → Evaluate ACC → Collect log events
           → Flush logger → Update dashboard → Schedule next cycle
           → Repeat until completed → Shutdown
```

`std::chrono::steady_clock` and `std::this_thread::sleep_until()` maintain nominal periodic execution without creating a worker thread. Missed deadlines are skipped without dropping simulation samples. This is not a hard real-time guarantee.

## Diagnostic policy

Thresholds are simulation configuration values, not manufacturer specifications or validated safety limits. Values below are the agreed default policy.

| Signal | Valid range | Normal | Warning | Error | Critical |
|---|---|---|---|---|---|
| Speed (km/h) | 0–220 | ≤100 | >100–120 | >120–<150 | ≥150 |
| Radar distance (m) | 0–150 | >50 | >30–50 | >10–30 | ≤10 |
| Engine temperature (°C) | 0–150 | <95 | 95–<105 | 105–<115 | ≥115 |
| Battery charge (%) | 0–100 | >30 | >15–30 | >5–15 | ≤5 |
| Battery temperature (°C) | −40–100 | <40 | 40–<50 | 50–<60 | ≥60 |
| Fuel level (%) | 0–100 | >25 | >10–25 | >5–10 | ≤5 |

Unavailable, non-finite and out-of-range measurements are handled explicitly. Invalid or unavailable readings have no diagnostic severity and must not be interpreted as actual zero-valued measurements.

## Corrective control policy (ACC V1.2)

| Condition | Requested action |
|---|---|
| Normal or warning severity | No corrective action |
| Speed error | ReduceSpeed |
| Critical speed | LimitSpeed |
| Radar distance error | ReduceSpeed |
| Critical radar distance | EmergencyBrake |
| Engine or battery temperature error | ReduceSpeed |
| Critical engine or battery temperature | ControlledStop |
| Critical battery charge | ControlledStop |
| Invalid/unavailable speed, radar or engine temperature | ControlledStop |
| Fuel faults | Diagnostic reporting only |

The default reduction/limitation target is 100 km/h; stopping actions target 0 km/h. Emergency braking outranks controlled stopping, which outranks speed reduction/limitation. Equal-priority actions prefer a lower target; equal-target LimitSpeed takes precedence over ReduceSpeed.

Non-emergency protection is reevaluated each cycle and clears or de-escalates when the current conditions permit. If the target is already achieved, the published command becomes `NoAction` even while protection remains active. Emergency protection stays latched until an eligible explicit reset or the start of an independent simulation scenario. Explicit reset requires zero valid speed, normal valid speed/radar/engine-temperature diagnostics and no current corrective requirement. No interactive reset command is exposed in the current application.

ACC publishes simulated corrective commands only; the predefined telemetry sequence is not changed by these commands.

## Simulation scenarios

| Scenario | Samples | Global cycles | Purpose |
|---|---:|---|---|
| Speed Reduction | 13 | 1–13 | Temperature-related reduction, target achievement and recovery |
| Speed Limitation | 13 | 14–26 | Excessive speed and dynamic de-escalation |
| Controlled Stop | 12 | 27–38 | Critical overheating and protection recovery |
| Emergency Braking | 12 | 39–50 | Unsafe proximity and emergency latching |
| Multiple Faults | 14 | 51–64 | Simultaneous faults, arbitration and invalid radar reading |
| **Total** | **64** | **1–64** | |

Scenario boundaries reset ACC protection and dashboard history while preserving the global cycle counter and logger state. A nominal uninterrupted run takes approximately 63 seconds plus processing overhead.

## Project structure

```text
VehicleTelemetry/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   ├── CommonTypes.hpp
│   ├── SystemConfig.hpp
│   ├── SystemData.hpp
│   ├── Sensor.hpp
│   ├── SpeedSensor.hpp
│   ├── RadarSensor.hpp
│   ├── TemperatureSensor.hpp
│   ├── Battery.hpp
│   ├── FuelSensor.hpp
│   ├── SimulationEngine.hpp
│   ├── Diagnostics.hpp
│   ├── AdaptiveCruiseControl.hpp
│   ├── Logger.hpp
│   ├── Dashboard.hpp
│   └── Vehicle.hpp
├── src/
│   ├── main.cpp
│   ├── Sensor.cpp
│   ├── SpeedSensor.cpp
│   ├── RadarSensor.cpp
│   ├── TemperatureSensor.cpp
│   ├── Battery.cpp
│   ├── FuelSensor.cpp
│   ├── ScenarioData.hpp
│   ├── SimulationEngine.cpp
│   ├── Diagnostics.cpp
│   ├── AdaptiveCruiseControl.cpp
│   ├── Logger.cpp
│   ├── Dashboard.cpp
│   └── Vehicle.cpp
├── tests/
├── docs/
├── logs/                    # Runtime output
└── build/                   # Generated build files
```

## Build and run

### Linux / WSL (target environment)

Requirements: C++17-capable compiler, CMake 3.16 or later, Make, and a POSIX-compatible terminal. On Ubuntu/Debian, install the tools if required:

```bash
sudo apt install build-essential cmake
```

From the project root:

```bash
cmake -S . -B build -G "Unix Makefiles" -DBUILD_TESTING=OFF
cmake --build build --parallel
./build/vehicle_telemetry
```

Linux/WSL execution remains to be verified; the recorded successful build used Windows MSYS2.

### Windows / MSYS2 UCRT64 (development environment)

Install the compiler and Make in the MSYS2 UCRT64 terminal if needed:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make
```

Open PowerShell in the project root. With a fresh build directory (or after removing an incompatible generated build directory):

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake -S . -B build -G "MinGW Makefiles" `
  -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe" `
  -DCMAKE_MAKE_PROGRAM="C:/msys64/ucrt64/bin/mingw32-make.exe" `
  -DBUILD_TESTING=OFF
cmake --build build --parallel
.\build\vehicle_telemetry.exe
$LASTEXITCODE
```

Do not mix WinAVR Make with MSYS2 UCRT64 GCC. If execution fails with `0xC0000139` (`-1073741511`), check for incompatible runtime DLLs. During development, copying the matching UCRT64 libraries beside the executable resolved the reported launch issue:

```powershell
Copy-Item "C:\msys64\ucrt64\bin\libgcc_s_seh-1.dll" .\build\ -Force
Copy-Item "C:\msys64\ucrt64\bin\libwinpthread-1.dll" .\build\ -Force
Copy-Item "C:\msys64\ucrt64\bin\libstdc++-6.dll" .\build\ -Force
```

Use DLLs from the same trusted toolchain installation, not arbitrary downloads. If switching build generators or toolchains, use a separate build directory or remove the old generated build directory first.

## Logging and dashboard

The logger writes to `logs/vehicle_telemetry.log` relative to the working directory. Records include timestamps, global cycle IDs, severity, source, telemetry, diagnostics and control information. Existing logs are retained in append mode.

Monitor the log from a second terminal:

```bash
tail -f logs/vehicle_telemetry.log
```

```powershell
Get-Content .\logs\vehicle_telemetry.log -Tail 3 -Wait
```

**Observed record (cycle 4):** engine temperature 105°C, speed 110 km/h, engine diagnostic Error, ACC ProtectionActive, ReduceSpeed target 100 km/h.

The dashboard is intended to display ASCII magnitude bars and quantized historical trends, with ANSI formatting when supported. Invalid readings appear as missing data rather than real zeros. Live dashboard visibility on the Windows development environment is currently unresolved. To capture output for diagnosis:

```powershell
.\build\vehicle_telemetry.exe > dashboard_output.txt 2>&1
Get-Content .\dashboard_output.txt -Head 60
```

Let the simulation finish for orderly shutdown. Ctrl+C stops execution but graceful interruption handling has not yet been implemented.

## Testing and verification

### Recorded development status

| Verification item | Status |
|---|---|
| Windows MSYS2 UCRT64 CMake configuration and full build | Passed (reported local build) |
| Executable launch after matching runtime DLLs were supplied | Passed (reported local run) |
| Simulation reaches cycle 64 and records Completed shutdown | Observed in runtime log |
| Speed Reduction scenario, cycles 1–12 | Observed; corrective actions and protection transitions match the agreed policy |
| All remaining scenario outcomes and boundary conditions | Pending detailed verification |
| Live terminal dashboard | Display issue under investigation |
| Full unit and integration test suite | Not yet verified |
| Linux/WSL target execution | Not yet verified |
| Sanitizer and extended-duration testing | Not yet verified |

### CTest workflow

Once the test source files are complete, configure a separate build directory with testing enabled:

```bash
cmake -S . -B build-tests -DBUILD_TESTING=ON
cmake --build build-tests --parallel
ctest --test-dir build-tests --output-on-failure
```

The configured test groups are sensors, diagnostics, acc, simulation, logger, dashboard and integration. A skipped test is not a passing test. The current build configuration permits return code 77 to indicate a skipped test.

For supported Linux GCC/Clang environments, sanitizer testing can be configured separately:

```bash
cmake -S . -B build-sanitize -DBUILD_TESTING=ON -DENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-sanitize --parallel
ctest --test-dir build-sanitize --output-on-failure
```

## C++ and software engineering concepts demonstrated

- Abstraction, encapsulation, inheritance and runtime polymorphism.
- Composition, non-owning references, constructor dependency injection and const correctness.
- Singleton pattern, deleted copy/move operations, RAII and exception handling.
- Strongly typed enums, aggregate structures, `std::optional`, `std::array`, `std::string_view` and `constexpr` configuration.
- Circular buffers, deterministic datasets, compile-time assertions and priority arbitration.
- Modular interfaces, Doxygen-style documentation, CMake and CTest.

## Limitations and next steps

- Resolve live dashboard output and verify Linux/POSIX compatibility.
- Validate all 64 samples, failure recovery, invalid/unavailable sensor paths, and emergency reset conditions.
- Complete unit/integration tests, sanitizer checks and engineering documentation (SRS, SADD, UML and verification report).
- Add graceful SIGINT shutdown and strengthen exception-safe lifecycle handling.
- Logging is synchronous; a fixed number of buffer slots does not imply bounded message memory. Stream flush does not guarantee physical disk durability or exactly-once records after partial writes.
- No hardware interfaces, CAN communication, physical feedback model, production safety certification or hard real-time guarantees are claimed.

## Author

**Mohamed Aldreamly**  
Developed as an Embedded Linux Online Diploma Modern C++ / OOP project.

