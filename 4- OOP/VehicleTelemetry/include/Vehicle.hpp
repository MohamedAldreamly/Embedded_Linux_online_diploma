
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Vehicle.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the central system coordinator responsible for
 *     component ownership, dependency initialization, execution
 *     scheduling, and system lifecycle management.
 *
 * Responsibilities:
 *     - Own centralized system data.
 *     - Initialize and connect system components.
 *     - Coordinate telemetry processing.
 *     - Execute diagnostic and corrective control cycles.
 *     - Manage independent simulation scenario boundaries.
 *     - Collect and submit system logging events.
 *     - Update the terminal dashboard.
 *     - Manage system initialization and shutdown.
 *
 * Dependencies:
 *     - SystemData.hpp
 *     - SimulationEngine.hpp
 *     - Sensor.hpp
 *     - SpeedSensor.hpp
 *     - RadarSensor.hpp
 *     - TemperatureSensor.hpp
 *     - Battery.hpp
 *     - FuelSensor.hpp
 *     - Diagnostics.hpp
 *     - AdaptiveCruiseControl.hpp
 *     - Logger.hpp
 *     - Dashboard.hpp
 *     - <array>
 *     - <cstdint>
 *
 * Design Reference:
 *     SADD V1.0 with revised ACC protection policy V1.2.
 *
 ******************************************************************************/

/**
 * @file Vehicle.hpp
 * @brief Central vehicle telemetry system coordinator.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef VEHICLE_HPP
#define VEHICLE_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "SystemData.hpp"
#include "SimulationEngine.hpp"

#include "Sensor.hpp"
#include "SpeedSensor.hpp"
#include "RadarSensor.hpp"
#include "TemperatureSensor.hpp"
#include "Battery.hpp"
#include "FuelSensor.hpp"

#include "Diagnostics.hpp"
#include "AdaptiveCruiseControl.hpp"
#include "Logger.hpp"
#include "Dashboard.hpp"

#include <array>
#include <cstdint>

/*============================================================================
 * Class Definition
 *===========================================================================*/

/**
 * @class Vehicle
 * @brief Coordinates the complete vehicle telemetry simulation.
 *
 * @details
 * Owns centralized system data and all primary processing
 * components except the shared Logger singleton.
 *
 * Establishes non-owning references between components and
 * centralized data during construction.
 *
 * Executes simulation, sensor processing, diagnostics,
 * corrective control, logging, and dashboard updates
 * in a deterministic sequential order.
 *
 * @note Designed for single-threaded execution.
 * @note Centralized data must be constructed before its borrowers.
 * @note Copy and move operations are disabled to preserve
 *       internal reference and pointer relationships.
 *
 * @warning Intended for software simulation only.
 */
class Vehicle
{
private:
    /*========================================================================
     * Centralized System Data
     *=======================================================================*/

    /**
     * @brief Owns all centralized configuration and runtime data.
     *
     * @note Must be declared before components that reference its members.
     */
    SystemData data;

    /*========================================================================
     * Simulation Subsystem
     *=======================================================================*/

    /// Generates predefined raw telemetry samples.
    SimulationEngine simulation;

    /*========================================================================
     * Sensor Subsystem
     *=======================================================================*/

    /// Processes vehicle speed measurements.
    SpeedSensor speedSensor;

    /// Processes obstacle distance measurements.
    RadarSensor radarSensor;

    /// Processes engine temperature measurements.
    TemperatureSensor temperatureSensor;

    /// Processes battery charge and temperature measurements.
    Battery battery;

    /// Processes remaining fuel measurements.
    FuelSensor fuelSensor;

    /**
     * @brief Non-owning collection of sensor base-class pointers.
     *
     * @details
     * Provides a unified interface for processing all sensors
     * using runtime polymorphism.
     *
     * @note Referenced sensors are owned directly by Vehicle.
     * @note Pointers must not be deleted through this collection.
     */
    std::array<Sensor *, 5> sensors;

    /*========================================================================
     * Diagnostic and Control Subsystems
     *=======================================================================*/

    /// Evaluates processed telemetry severity.
    Diagnostics diagnostics;

    /// Determines corrective control actions.
    AdaptiveCruiseControl acc;

    /*========================================================================
     * Logging and Visualization
     *=======================================================================*/

    /// Non-owning reference to the shared Logger singleton.
    Logger &logger;

    /// Presents current system information and telemetry history.
    Dashboard dashboard;

    /*========================================================================
     * System Execution State
     *=======================================================================*/

    /// Global execution cycle identifier.
    std::uint64_t cycleID{0};

    /// Current overall system execution status.
    SystemStatus status{SystemStatus::Ready};

    /// Indicates whether system initialization has completed.
    bool initialized{false};

    /*========================================================================
     * Internal System Operations
     *=======================================================================*/

    /**
     * @brief Executes one complete system processing cycle.
     *
     * @pre The system must be initialized and running.
     * @pre The simulation must have at least one remaining sample.
     *
     * @post One simulation sample is fully processed.
     * @post Diagnostic and corrective control data are updated.
     * @post Logging and dashboard updates are attempted.
     */
    void executeCycle();

    /**
     * @brief Processes all registered sensor components.
     *
     * @details
     * Uses virtual dispatch through Sensor pointers.
     *
     * @post All six processed telemetry signals are updated.
     */
    void processSensors();

    /**
     * @brief Collects and submits current system log events.
     *
     * @post Current telemetry, diagnostics, and corrective control
     *       information are submitted to the logging subsystem.
     *
     * @note Successful submission does not imply file persistence.
     */
    void collectLogEvents();

    /**
     * @brief Updates the terminal dashboard.
     *
     * @post The current system cycle is presented to the user.
     */
    void updateDashboard();

public:
    /*========================================================================
     * Constructor
     *=======================================================================*/

    /**
     * @brief Constructs and connects all system components.
     *
     * @post Centralized data and owned components are initialized.
     * @post Internal references and sensor pointers are established.
     * @post System status is Ready.
     */
    Vehicle();

    /*========================================================================
     * Deleted Copy and Move Operations
     *=======================================================================*/

    Vehicle(const Vehicle &) = delete;

    Vehicle &operator=(const Vehicle &) = delete;

    Vehicle(Vehicle &&) = delete;

    Vehicle &operator=(Vehicle &&) = delete;

    /*========================================================================
     * System Lifecycle Interface
     *=======================================================================*/

    /**
     * @brief Initializes the vehicle telemetry system.
     *
     * @return true if the system is ready for execution.
     * @return false if a mandatory initialization condition fails.
     *
     * @note Logging initialization failure does not prevent simulation.
     * @note Reinitialization requires the previous run to be shut down.
     */
    bool initialize();

    /**
     * @brief Executes the complete predefined simulation.
     *
     * @pre The system must have been successfully initialized.
     *
     * @post System status becomes Completed after all samples
     *       have been processed, or Failed if execution fails.
     *
     * @note Uses steady-clock scheduling without busy waiting.
     * @note Does not provide hard real-time guarantees.
     */
    void run();

    /**
     * @brief Performs system shutdown and logging cleanup.
     *
     * @post Final logging operations are attempted.
     * @post Initialization state is cleared.
     *
     * @note Unwritten logging events are reported.
     * @note Completed and Failed states are preserved.
     */
    void shutdown();

    /**
     * @brief Returns the current system execution status.
     *
     * @return Current SystemStatus value.
     *
     * @note Provides read-only access to the system lifecycle state.
     */
    SystemStatus getStatus() const;
};

#endif // VEHICLE_HPP
