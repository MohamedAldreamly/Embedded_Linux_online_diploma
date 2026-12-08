
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : SimulationEngine.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the deterministic simulation engine responsible
 *     for generating raw vehicle telemetry.
 *
 * Responsibilities:
 *     - Generate predefined telemetry samples.
 *     - Manage simulation scenario progression.
 *     - Track the current simulation sample.
 *     - Maintain simulation execution status.
 *     - Detect simulation completion.
 *     - Support simulation reset.
 *
 * Dependencies:
 *     - CommonTypes.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file SimulationEngine.hpp
 * @brief Deterministic vehicle telemetry simulation interface.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef SIMULATION_ENGINE_HPP
#define SIMULATION_ENGINE_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "CommonTypes.hpp"

/*============================================================================
 * Class Definition
 *===========================================================================*/

/**
 * @class SimulationEngine
 * @brief Generates deterministic raw vehicle telemetry.
 *
 * @details
 * Executes predefined simulation scenarios sequentially
 * and publishes one complete telemetry sample during each
 * successful read operation.
 *
 * Maintains scenario identity, sample progression, and
 * simulation execution status.
 *
 * @note The simulation engine does not own its output data.
 * @note Telemetry samples are generated independently of control commands.
 * @note Sensor validation is performed by the sensor subsystem.
 * @note Execution timing is managed externally by Vehicle.
 * @note No dynamic memory allocation is required.
 *
 * @see RawTelemetryData
 * @see ScenarioType
 * @see ScenarioStatus
 */
class SimulationEngine
{
private:
    /*========================================================================
     * External Data Reference
     *=======================================================================*/

    /**
     * @brief Non-owning reference to centralized raw telemetry.
     *
     * @details
     * Provides the destination for the generated telemetry samples.
     */
    RawTelemetryData &output;

    /*========================================================================
     * Internal Simulation State
     *=======================================================================*/

    /**
     * @brief Currently selected simulation scenario.
     *
     * @note Initially set to SpeedReduction.
     */
    ScenarioType currentScenario{
        ScenarioType::SpeedReduction};

    /**
     * @brief Current simulation execution status.
     *
     * @details
     * Indicates whether the simulation is ready, running,
     * or completed.
     */
    ScenarioStatus status{
        ScenarioStatus::Ready};

    /**
     * @brief Zero-based index of the next simulation sample.
     *
     * @details
     * Tracks sample progression within the current scenario.
     *
     * @note Reset to zero whenever a new scenario begins.
     */
    unsigned int cycleCounter{0};

    /*========================================================================
     * Internal Simulation Functions
     *=======================================================================*/

    /**
     * @brief Publishes the selected raw telemetry sample.
     *
     * @details
     * Selects the appropriate predefined dataset according
     * to the current scenario and sample index.
     *
     * @pre cycleCounter must identify a valid sample.
     *
     * @post All six centralized raw telemetry signals are updated.
     */
    void generateScenarioData();

    /**
     * @brief Advances the current sample index.
     *
     * @post cycleCounter is incremented by one.
     */
    void advanceCycle();

    /**
     * @brief Advances to the next predefined simulation scenario.
     *
     * @pre The current scenario has no remaining samples.
     * @pre The final scenario has not been completed.
     *
     * @post The next scenario is selected.
     * @post cycleCounter is reset to zero.
     */
    void advanceScenario();

    /**
     * @brief Checks whether the complete simulation has finished.
     *
     * @details
     * Evaluates the current scenario and sample index to
     * determine whether all predefined samples have been published.
     *
     * @post Status becomes Completed after the final sample
     *       of the final scenario is published.
     */
    void checkCompletion();

public:
    /*========================================================================
     * Constructor
     *=======================================================================*/

    /**
     * @brief Constructs the deterministic simulation engine.
     *
     * @param[out] output Centralized raw telemetry data.
     *
     * @pre The referenced telemetry object must outlive this component.
     *
     * @post The output reference is initialized.
     * @post The initial scenario is SpeedReduction.
     * @post The initial simulation status is Ready.
     */
    explicit SimulationEngine(
        RawTelemetryData &output);

    /*========================================================================
     * Public Simulation Interface
     *=======================================================================*/

    /**
     * @brief Publishes the next predefined simulation sample.
     *
     * @details
     * Starts simulation execution if required, advances
     * scenario boundaries, publishes the selected sample,
     * updates the sample index, and checks completion.
     *
     * @post Raw telemetry contains the next simulation sample,
     *       unless simulation is already completed.
     *
     * @note Calls after completion have no effect.
     *
     * @note The current scenario remains associated with the
     *       published sample until the next read operation.
     *
     * @note The final sample must still be processed by the caller,
     *       even when the status becomes Completed.
     */
    void read();

    /**
     * @brief Restores the initial simulation state.
     *
     * @post The first scenario is selected.
     * @post The sample index is reset to zero.
     * @post Simulation status is Ready.
     * @post Raw telemetry contains default unavailable readings.
     */
    void reset();

    /**
     * @brief Returns the current simulation execution status.
     *
     * @return Current ScenarioStatus value.
     */
    ScenarioStatus getStatus() const;

    /**
     * @brief Returns the current simulation scenario.
     *
     * @return Current ScenarioType value.
     *
     * @note After a successful read, identifies the scenario
     *       associated with the published telemetry sample.
     */
    ScenarioType getCurrentScenario() const;
};

/*============================================================================
 * End of File
 *===========================================================================*/

#endif // SIMULATION_ENGINE_HPP
