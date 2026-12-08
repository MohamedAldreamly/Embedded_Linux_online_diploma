
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Dashboard.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the terminal-based dashboard responsible for
 *     presenting telemetry, diagnostics, control commands,
 *     historical trends, and system status.
 *
 * Responsibilities:
 *     - Display current processed telemetry readings.
 *     - Display diagnostic severity and reading validity.
 *     - Maintain fixed-capacity telemetry history.
 *     - Display historical telemetry trends.
 *     - Present corrective control commands.
 *     - Present simulation and logging status.
 *
 * Dependencies:
 *     - CommonTypes.hpp
 *     - SystemConfig.hpp
 *     - <array>
 *     - <cstddef>
 *     - <cstdint>
 *
 * Design Reference:
 *     SADD V1.0 with revised ACC protection policy V1.2.
 *
 ******************************************************************************/

/**
 * @file Dashboard.hpp
 * @brief Terminal-based vehicle telemetry dashboard interface.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef DASHBOARD_HPP
#define DASHBOARD_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "CommonTypes.hpp"
#include "SystemConfig.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

/*============================================================================
 * Class Definition
 *===========================================================================*/

/**
 * @class Dashboard
 * @brief Displays vehicle telemetry and system execution information.
 *
 * @details
 * Provides a terminal-based user interface for the current
 * telemetry measurements, diagnostic results, corrective
 * control commands, and recent measurement history.
 *
 * Maintains a fixed-capacity circular history independently
 * for each of the six telemetry signals.
 *
 * @note The dashboard does not own its referenced system data.
 * @note Historical readings are owned by the dashboard.
 * @note The dashboard does not modify diagnostic or control data.
 * @note Designed for single-threaded terminal execution.
 *
 * @see ProcessedTelemetryData
 * @see DiagnosticReport
 * @see ControlCommand
 * @see LoggerStatus
 */
class Dashboard
{
private:
    /*========================================================================
     * External Data References
     *=======================================================================*/

    /**
     * @brief Read-only reference to processed telemetry.
     */
    const ProcessedTelemetryData &telemetry;

    /**
     * @brief Read-only reference to diagnostic results.
     */
    const DiagnosticReport &report;

    /**
     * @brief Read-only reference to the published control command.
     */
    const ControlCommand &command;

    /*========================================================================
     * Telemetry History
     *=======================================================================*/

    /**
     * @brief Circular history storage for all six telemetry signals.
     *
     * @details
     * Each row represents a telemetry signal.
     * Each column represents one historical sample.
     *
     * @note Invalid and unavailable reading statuses are preserved.
     */
    std::array<
        std::array<
            SensorReading,
            Config::DASHBOARD_HISTORY_SIZE>,
        6>
        history{};

    /**
     * @brief Index of the next history insertion position.
     */
    std::size_t writeIndex{0};

    /**
     * @brief Number of historical samples currently retained.
     */
    std::size_t sampleCount{0};

    /*========================================================================
     * Internal Dashboard Functions
     *=======================================================================*/

    /**
     * @brief Stores the current telemetry readings in history.
     *
     * @post All six current readings are copied into history.
     * @post The insertion index is advanced.
     * @post The history capacity is not exceeded.
     */
    void updateHistory();

    /**
     * @brief Displays current processed telemetry readings.
     *
     * @note Invalid readings are not displayed as real zero values.
     */
    void displayTelemetry() const;

    /**
     * @brief Displays recent telemetry trends.
     *
     * @details
     * Historical samples are displayed from oldest to newest.
     * Invalid and unavailable readings are shown as missing data.
     */
    void displayTrends() const;

    /**
     * @brief Displays all current diagnostic results.
     *
     * @note Readings without diagnostic severity are identified
     *       using their validation status.
     */
    void displayDiagnostics() const;

    /**
     * @brief Displays the currently published corrective command.
     *
     * @note The published command may be NoAction while
     *       an internal ACC protection remains active.
     */
    void displayControlCommand() const;

public:
    /*========================================================================
     * Constructor
     *=======================================================================*/

    /**
     * @brief Constructs the vehicle telemetry dashboard.
     *
     * @param[in] telemetry Centralized processed telemetry data.
     * @param[in] report Centralized diagnostic report.
     * @param[in] command Centralized corrective control command.
     *
     * @pre All referenced objects must outlive the dashboard.
     *
     * @post Data references are initialized.
     * @post Telemetry history is initially empty.
     */
    Dashboard(
        const ProcessedTelemetryData &telemetry,
        const DiagnosticReport &report,
        const ControlCommand &command);

    /*========================================================================
     * Public Dashboard Interface
     *=======================================================================*/

    /**
     * @brief Updates and displays the current dashboard frame.
     *
     * @param[in] scenario Current simulation scenario.
     * @param[in] cycleID Global system execution cycle.
     * @param[in] controlState Current ACC protection state.
     * @param[in] systemStatus Overall system execution status.
     * @param[in] loggerStatus Current logging subsystem status.
     *
     * @pre Referenced data must represent the current system cycle.
     *
     * @post Current telemetry is added to history.
     * @post A complete dashboard frame is written to the terminal.
     *
     * @note Call once per processed simulation sample.
     */
    void display(
        ScenarioType scenario,
        std::uint64_t cycleID,
        ControlState controlState,
        SystemStatus systemStatus,
        const LoggerStatus &loggerStatus);

    /**
     * @brief Clears all retained telemetry history.
     *
     * @post History contains no retained samples.
     * @post The insertion index and sample count are reset.
     *
     * @note Intended for independent simulation scenario boundaries.
     */
    void resetHistory();
};

/*============================================================================
 * Compile-Time Configuration Validation
 *===========================================================================*/

static_assert(
    Config::DASHBOARD_HISTORY_SIZE > 0,
    "Dashboard history capacity must be greater than zero.");

#endif // DASHBOARD_HPP
