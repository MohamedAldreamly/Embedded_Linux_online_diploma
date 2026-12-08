
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : SimulationEngine.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements deterministic telemetry generation,
 *     scenario progression, and simulation lifecycle management.
 *
 * Responsibilities:
 *     - Initialize centralized telemetry references.
 *     - Publish predefined raw telemetry samples.
 *     - Advance sample and scenario indices.
 *     - Maintain simulation execution status.
 *     - Detect simulation completion.
 *     - Restore the initial simulation state.
 *
 * Dependencies:
 *     - SimulationEngine.hpp
 *     - ScenarioData.hpp
 *     - <cstddef>
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file SimulationEngine.cpp
 * @brief Implementation of deterministic telemetry simulation.
 */

#include "SimulationEngine.hpp"
#include "ScenarioData.hpp"

#include <cstddef>

/*============================================================================
 * Internal Dataset Utilities
 *===========================================================================*/

namespace
{

    /**
     * @brief Returns the number of predefined samples in a scenario.
     *
     * @param[in] scenario Requested simulation scenario.
     *
     * @return Number of simulation samples.
     *
     * @note This helper has internal linkage and is not part
     *       of the public SimulationEngine interface.
     */
    constexpr std::size_t getScenarioSampleCount(
        ScenarioType scenario)
    {
        switch (scenario)
        {
        case ScenarioType::SpeedReduction:

            return ScenarioData::SPEED_REDUCTION.size();

        case ScenarioType::SpeedLimitation:

            return ScenarioData::SPEED_LIMITATION.size();

        case ScenarioType::ControlledStop:

            return ScenarioData::CONTROLLED_STOP.size();

        case ScenarioType::EmergencyBraking:

            return ScenarioData::EMERGENCY_BRAKING.size();

        case ScenarioType::MultipleFaults:

            return ScenarioData::MULTIPLE_FAULTS.size();
        }

        return 0;
    }

} // Anonymous namespace

/*============================================================================
 * Constructor
 *===========================================================================*/

SimulationEngine::SimulationEngine(
    RawTelemetryData &output)
    : output{output}
{
}

/*============================================================================
 * Raw Telemetry Generation
 *===========================================================================*/

void SimulationEngine::generateScenarioData()
{
    // Publish the complete telemetry sample to prevent stale
    // readings from remaining between consecutive cycles.

    switch (currentScenario)
    {
    case ScenarioType::SpeedReduction:

        output =
            ScenarioData::SPEED_REDUCTION[cycleCounter];

        break;

    case ScenarioType::SpeedLimitation:

        output =
            ScenarioData::SPEED_LIMITATION[cycleCounter];

        break;

    case ScenarioType::ControlledStop:

        output =
            ScenarioData::CONTROLLED_STOP[cycleCounter];

        break;

    case ScenarioType::EmergencyBraking:

        output =
            ScenarioData::EMERGENCY_BRAKING[cycleCounter];

        break;

    case ScenarioType::MultipleFaults:

        output =
            ScenarioData::MULTIPLE_FAULTS[cycleCounter];

        break;
    }
}

/*============================================================================
 * Sample Progression
 *===========================================================================*/

void SimulationEngine::advanceCycle()
{
    ++cycleCounter;
}

/*============================================================================
 * Scenario Progression
 *===========================================================================*/

void SimulationEngine::advanceScenario()
{
    // Explicit scenario transitions avoid depending on
    // the numerical representation of ScenarioType.

    switch (currentScenario)
    {
    case ScenarioType::SpeedReduction:

        currentScenario =
            ScenarioType::SpeedLimitation;

        break;

    case ScenarioType::SpeedLimitation:

        currentScenario =
            ScenarioType::ControlledStop;

        break;

    case ScenarioType::ControlledStop:

        currentScenario =
            ScenarioType::EmergencyBraking;

        break;

    case ScenarioType::EmergencyBraking:

        currentScenario =
            ScenarioType::MultipleFaults;

        break;

    case ScenarioType::MultipleFaults:

        // No additional scenarios remain.

        return;
    }

    // Each new scenario begins from its first sample.

    cycleCounter = 0;
}

/*============================================================================
 * Simulation Completion Detection
 *===========================================================================*/

void SimulationEngine::checkCompletion()
{
    // Completion is reached only after publishing
    // the last sample of the final scenario.

    if (
        currentScenario == ScenarioType::MultipleFaults &&
        cycleCounter >= getScenarioSampleCount(currentScenario))
    {
        status = ScenarioStatus::Completed;
    }
}

/*============================================================================
 * Public Simulation Interface
 *===========================================================================*/

void SimulationEngine::read()
{
    // Prevent additional sample access after completion.

    if (status == ScenarioStatus::Completed)
    {
        return;
    }

    // The first read operation starts simulation execution.

    if (status == ScenarioStatus::Ready)
    {
        status = ScenarioStatus::Running;
    }

    // Advance scenario boundaries before generating the next
    // sample so that scenario identity remains associated with
    // the previously published sample throughout its cycle.

    if (
        cycleCounter >=
        getScenarioSampleCount(currentScenario))
    {
        advanceScenario();
    }

    // Publish exactly one complete telemetry sample.

    generateScenarioData();

    // Prepare the sample index for the next execution cycle.

    advanceCycle();

    // Detect completion after publishing the final sample.

    checkCompletion();
}

/*============================================================================
 * Simulation Reset
 *===========================================================================*/

void SimulationEngine::reset()
{
    currentScenario =
        ScenarioType::SpeedReduction;

    status =
        ScenarioStatus::Ready;

    cycleCounter = 0;

    // Clear previously generated telemetry readings.

    output = {};
}

/*============================================================================
 * Simulation Status Access
 *===========================================================================*/

ScenarioStatus SimulationEngine::getStatus() const
{
    return status;
}

/*============================================================================
 * Current Scenario Access
 *===========================================================================*/

ScenarioType SimulationEngine::getCurrentScenario() const
{
    return currentScenario;
}

/*============================================================================
 * End of File
 *===========================================================================*/
