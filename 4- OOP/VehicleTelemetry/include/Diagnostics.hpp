
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Diagnostics.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the diagnostic component responsible for evaluating
 *     processed telemetry signals and determining their severity.
 *
 * Responsibilities:
 *     - Access processed telemetry measurements.
 *     - Access centralized diagnostic thresholds.
 *     - Evaluate all six telemetry signals independently.
 *     - Preserve sensor identity and reading validation status.
 *     - Classify valid readings into diagnostic severity levels.
 *     - Publish the complete diagnostic report.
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
 * @file Diagnostics.hpp
 * @brief Vehicle telemetry diagnostic component interface.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef DIAGNOSTICS_HPP
#define DIAGNOSTICS_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "CommonTypes.hpp"
#include "SystemConfig.hpp"

/*============================================================================
 * Class Definition
 *===========================================================================*/

/**
 * @class Diagnostics
 * @brief Evaluates processed telemetry and generates diagnostic results.
 *
 * @details
 * Classifies valid telemetry readings into Normal, Warning,
 * Error, or Critical severity levels using the configured thresholds.
 *
 * Invalid and unavailable readings retain their validation status
 * without receiving a diagnostic severity.
 *
 * All six telemetry signals are evaluated independently during
 * each system execution cycle.
 *
 * @note Diagnostics does not perform raw sensor validation.
 * @note Diagnostics does not generate corrective control commands.
 * @note The component does not own its referenced data.
 *
 * @see ProcessedTelemetryData
 * @see DiagnosticReport
 * @see DiagnosticThresholds
 * @see SystemConfig
 */
class Diagnostics
{
private:
    /*========================================================================
     * Data References
     *=======================================================================*/

    /**
     * @brief Non-owning read-only reference to processed telemetry.
     *
     * @details
     * Provides access to all six validated telemetry signals.
     */
    const ProcessedTelemetryData &input;

    /**
     * @brief Non-owning reference to the centralized diagnostic report.
     *
     * @details
     * Stores the diagnostic results generated during each execution cycle.
     */
    DiagnosticReport &output;

    /**
     * @brief Non-owning read-only reference to system configuration.
     *
     * @details
     * Provides access to the diagnostic thresholds associated
     * with each telemetry signal.
     */
    const SystemConfig &config;

    /*========================================================================
     * Individual Signal Evaluation
     *=======================================================================*/

    /**
     * @brief Evaluates vehicle speed.
     *
     * @details
     * Classifies valid speed readings using increasing severity
     * thresholds.
     *
     * @post output.results[0] contains the current speed diagnosis.
     *
     * @note Sensor ID: 1.
     */
    void evaluateSpeed();

    /**
     * @brief Evaluates obstacle distance.
     *
     * @details
     * Diagnostic severity increases as obstacle distance decreases.
     *
     * @post output.results[1] contains the current radar diagnosis.
     *
     * @note Sensor ID: 2.
     */
    void evaluateRadarDistance();

    /**
     * @brief Evaluates engine temperature.
     *
     * @details
     * Diagnostic severity increases as engine temperature increases.
     *
     * @post output.results[2] contains the current engine diagnosis.
     *
     * @note Sensor ID: 3.
     */
    void evaluateEngineTemperature();

    /**
     * @brief Evaluates battery charge.
     *
     * @details
     * Diagnostic severity increases as battery charge decreases.
     *
     * @post output.results[3] contains the current charge diagnosis.
     *
     * @note Sensor ID: 4.
     */
    void evaluateBatteryCharge();

    /**
     * @brief Evaluates battery temperature.
     *
     * @details
     * Diagnostic severity increases as battery temperature increases.
     *
     * @post output.results[4] contains the current battery
     *       temperature diagnosis.
     *
     * @note Sensor ID: 4.
     */
    void evaluateBatteryTemperature();

    /**
     * @brief Evaluates remaining fuel level.
     *
     * @details
     * Diagnostic severity increases as available fuel decreases.
     *
     * @post output.results[5] contains the current fuel diagnosis.
     *
     * @note Sensor ID: 5.
     */
    void evaluateFuelLevel();

public:
    /*========================================================================
     * Constructor
     *=======================================================================*/

    /**
     * @brief Constructs the diagnostic component.
     *
     * @param[in] input Centralized processed telemetry data.
     * @param[out] output Centralized diagnostic report.
     * @param[in] config Centralized system configuration.
     *
     * @pre All referenced objects must outlive this component.
     * @pre Diagnostic thresholds must be correctly configured.
     *
     * @post All data references are initialized.
     */
    Diagnostics(
        const ProcessedTelemetryData &input,
        DiagnosticReport &output,
        const SystemConfig &config);

    /*========================================================================
     * Public Diagnostic Interface
     *=======================================================================*/

    /**
     * @brief Evaluates all processed telemetry signals.
     *
     * @details
     * Updates diagnostic results in the following order:
     *
     *     1. Vehicle speed.
     *     2. Radar distance.
     *     3. Engine temperature.
     *     4. Battery charge.
     *     5. Battery temperature.
     *     6. Fuel level.
     *
     * @pre Processed telemetry data must represent the current cycle.
     * @pre Valid readings must have passed sensor validation.
     *
     * @post All six diagnostic results are updated.
     * @post Invalid or unavailable readings have no severity.
     * @post No stale diagnostic severity is retained.
     *
     * @note Control decisions are handled separately by
     *       AdaptiveCruiseControl.
     */
    void evaluate();
};

/*============================================================================
 * End of File
 *===========================================================================*/

#endif // DIAGNOSTICS_HPP
