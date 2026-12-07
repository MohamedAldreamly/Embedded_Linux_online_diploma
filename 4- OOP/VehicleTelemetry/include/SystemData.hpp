
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : SystemData.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the centralized data ownership container used by
 *     the vehicle telemetry and diagnostic system.
 *
 * Responsibilities:
 *     - Own the immutable system configuration.
 *     - Own raw and processed telemetry data.
 *     - Own diagnostic results.
 *     - Own the current corrective control command.
 *     - Restrict direct access to the vehicle coordinator.
 *     - Maintain stable data objects throughout system execution.
 *
 * Dependencies:
 *     - CommonTypes.hpp
 *     - SystemConfig.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file SystemData.hpp
 * @brief Centralized system data ownership and encapsulation.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef SYSTEM_DATA_HPP
#define SYSTEM_DATA_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "CommonTypes.hpp"
#include "SystemConfig.hpp"

/*============================================================================
 * Class Definition
 *===========================================================================*/

/**
 * @class SystemData
 * @brief Owns the centralized configuration and runtime data.
 *
 * @details
 * Provides a single ownership location for all shared telemetry,
 * diagnostic, and control data used by the application.
 *
 * The Vehicle coordinator establishes controlled access by passing
 * references to the specific data required by each component.
 *
 * SystemData does not perform sensor processing, diagnostic
 * evaluation, control decisions, logging, or data presentation.
 *
 * @note System configuration remains immutable throughout the
 *       lifetime of the SystemData object.
 *
 * @note Runtime data objects are reused across execution cycles.
 *
 * @note The Vehicle class owns the SystemData instance and must
 *       maintain its lifetime while dependent components hold
 *       references to its members.
 *
 * @see Vehicle
 * @see SystemConfig
 * @see RawTelemetryData
 * @see ProcessedTelemetryData
 * @see DiagnosticReport
 * @see ControlCommand
 */
class SystemData
{
private:
    /*========================================================================
     * System Configuration
     *=======================================================================*/

    /**
     * @brief Immutable centralized system configuration.
     *
     * @details
     * Contains measurement ranges, diagnostic thresholds,
     * control parameters, and system execution timing.
     */
    const SystemConfig config{};

    /*========================================================================
     * Telemetry Data
     *=======================================================================*/

    /**
     * @brief Centralized raw telemetry data.
     *
     * @details
     * Updated by the SimulationEngine and consumed by the
     * corresponding sensor components.
     */
    RawTelemetryData rawData{};

    /**
     * @brief Centralized processed telemetry data.
     *
     * @details
     * Updated by sensor components after validating their
     * corresponding raw measurements.
     *
     * Consumed by Diagnostics, AdaptiveCruiseControl,
     * Dashboard, and the Vehicle coordinator as required.
     */
    ProcessedTelemetryData processedData{};

    /*========================================================================
     * Diagnostic Data
     *=======================================================================*/

    /**
     * @brief Diagnostic results for all telemetry signals.
     *
     * @details
     * Updated by Diagnostics during each execution cycle.
     * Consumed by AdaptiveCruiseControl, Dashboard, and
     * the Vehicle coordinator.
     */
    DiagnosticReport diagnosticReport{};

    /*========================================================================
     * Control Data
     *=======================================================================*/

    /**
     * @brief Current corrective control command.
     *
     * @details
     * Updated by AdaptiveCruiseControl after evaluating
     * diagnostic results and protection requirements.
     *
     * The command represents a simulated corrective decision
     * rather than direct physical actuator operation.
     */
    ControlCommand controlCommand{};

    /*========================================================================
     * Controlled Access
     *=======================================================================*/

    /**
     * @brief Grants the Vehicle coordinator access to private data.
     *
     * @details
     * Allows Vehicle to establish references between the
     * centralized data objects and their corresponding consumers.
     *
     * Other system components do not receive unrestricted
     * access to the complete SystemData object.
     */
    friend class Vehicle;
};

/*============================================================================
 * End of File
 *===========================================================================*/

#endif // SYSTEM_DATA_HPP
