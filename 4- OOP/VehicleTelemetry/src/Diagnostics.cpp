
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Diagnostics.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements diagnostic evaluation of processed vehicle
 *     telemetry signals.
 *
 * Responsibilities:
 *     - Initialize diagnostic data references.
 *     - Evaluate all six telemetry signals independently.
 *     - Preserve sensor identity and reading validation status.
 *     - Apply signal-specific diagnostic thresholds.
 *     - Publish the current diagnostic severity.
 *     - Prevent stale diagnostic results.
 *
 * Dependencies:
 *     - Diagnostics.hpp
 *     - <optional>
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file Diagnostics.cpp
 * @brief Implementation of vehicle telemetry diagnostic evaluation.
 */

#include "Diagnostics.hpp"

#include <optional>

/*============================================================================
 * Constructor
 *===========================================================================*/

Diagnostics::Diagnostics(
    const ProcessedTelemetryData &input,
    DiagnosticReport &output,
    const SystemConfig &config)
    : input{input},
      output{output},
      config{config}
{
}

/*============================================================================
 * Public Diagnostic Interface
 *===========================================================================*/

void Diagnostics::evaluate()
{
    evaluateSpeed();
    evaluateRadarDistance();
    evaluateEngineTemperature();
    evaluateBatteryCharge();
    evaluateBatteryTemperature();
    evaluateFuelLevel();
}

/*============================================================================
 * Vehicle Speed Evaluation
 *===========================================================================*/

void Diagnostics::evaluateSpeed()
{
    const SensorReading &reading = input.speed;

    const DiagnosticThresholds &thresholds =
        config.speed.thresholds;

    DiagnosticResult &result = output.results[0];

    // Initialize the current diagnostic result.
    result = {
        1,
        SignalType::Speed,
        reading.status,
        std::nullopt};

    // Invalid or unavailable readings have no severity.
    if (reading.status != ReadingStatus::Valid)
    {
        return;
    }

    // Evaluate severity from highest to lowest.
    if (reading.value >= thresholds.critical)
    {
        result.severity = Severity::Critical;
    }
    else if (reading.value > thresholds.error)
    {
        result.severity = Severity::Error;
    }
    else if (reading.value > thresholds.warning)
    {
        result.severity = Severity::Warning;
    }
    else
    {
        result.severity = Severity::Normal;
    }
}

/*============================================================================
 * Radar Distance Evaluation
 *===========================================================================*/

void Diagnostics::evaluateRadarDistance()
{
    const SensorReading &reading = input.radarDistance;

    const DiagnosticThresholds &thresholds =
        config.radarDistance.thresholds;

    DiagnosticResult &result = output.results[1];

    // Initialize the current diagnostic result.
    result = {
        2,
        SignalType::RadarDistance,
        reading.status,
        std::nullopt};

    // Invalid or unavailable readings have no severity.
    if (reading.status != ReadingStatus::Valid)
    {
        return;
    }

    // Severity increases as obstacle distance decreases.
    if (reading.value <= thresholds.critical)
    {
        result.severity = Severity::Critical;
    }
    else if (reading.value <= thresholds.error)
    {
        result.severity = Severity::Error;
    }
    else if (reading.value <= thresholds.warning)
    {
        result.severity = Severity::Warning;
    }
    else
    {
        result.severity = Severity::Normal;
    }
}

/*============================================================================
 * Engine Temperature Evaluation
 *===========================================================================*/

void Diagnostics::evaluateEngineTemperature()
{
    const SensorReading &reading = input.engineTemperature;

    const DiagnosticThresholds &thresholds =
        config.engineTemperature.thresholds;

    DiagnosticResult &result = output.results[2];

    // Initialize the current diagnostic result.
    result = {
        3,
        SignalType::EngineTemperature,
        reading.status,
        std::nullopt};

    // Invalid or unavailable readings have no severity.
    if (reading.status != ReadingStatus::Valid)
    {
        return;
    }

    // Severity increases as engine temperature increases.
    if (reading.value >= thresholds.critical)
    {
        result.severity = Severity::Critical;
    }
    else if (reading.value >= thresholds.error)
    {
        result.severity = Severity::Error;
    }
    else if (reading.value >= thresholds.warning)
    {
        result.severity = Severity::Warning;
    }
    else
    {
        result.severity = Severity::Normal;
    }
}

/*============================================================================
 * Battery Charge Evaluation
 *===========================================================================*/

void Diagnostics::evaluateBatteryCharge()
{
    const SensorReading &reading = input.batteryCharge;

    const DiagnosticThresholds &thresholds =
        config.batteryCharge.thresholds;

    DiagnosticResult &result = output.results[3];

    // Initialize the current diagnostic result.
    result = {
        4,
        SignalType::BatteryCharge,
        reading.status,
        std::nullopt};

    // Invalid or unavailable readings have no severity.
    if (reading.status != ReadingStatus::Valid)
    {
        return;
    }

    // Severity increases as battery charge decreases.
    if (reading.value <= thresholds.critical)
    {
        result.severity = Severity::Critical;
    }
    else if (reading.value <= thresholds.error)
    {
        result.severity = Severity::Error;
    }
    else if (reading.value <= thresholds.warning)
    {
        result.severity = Severity::Warning;
    }
    else
    {
        result.severity = Severity::Normal;
    }
}

/*============================================================================
 * Battery Temperature Evaluation
 *===========================================================================*/

void Diagnostics::evaluateBatteryTemperature()
{
    const SensorReading &reading = input.batteryTemperature;

    const DiagnosticThresholds &thresholds =
        config.batteryTemperature.thresholds;

    DiagnosticResult &result = output.results[4];

    // Initialize the current diagnostic result.
    result = {
        4,
        SignalType::BatteryTemperature,
        reading.status,
        std::nullopt};

    // Invalid or unavailable readings have no severity.
    if (reading.status != ReadingStatus::Valid)
    {
        return;
    }

    // Severity increases as battery temperature increases.
    if (reading.value >= thresholds.critical)
    {
        result.severity = Severity::Critical;
    }
    else if (reading.value >= thresholds.error)
    {
        result.severity = Severity::Error;
    }
    else if (reading.value >= thresholds.warning)
    {
        result.severity = Severity::Warning;
    }
    else
    {
        result.severity = Severity::Normal;
    }
}

/*============================================================================
 * Fuel Level Evaluation
 *===========================================================================*/

void Diagnostics::evaluateFuelLevel()
{
    const SensorReading &reading = input.fuelLevel;

    const DiagnosticThresholds &thresholds =
        config.fuelLevel.thresholds;

    DiagnosticResult &result = output.results[5];

    // Initialize the current diagnostic result.
    result = {
        5,
        SignalType::FuelLevel,
        reading.status,
        std::nullopt};

    // Invalid or unavailable readings have no severity.
    if (reading.status != ReadingStatus::Valid)
    {
        return;
    }

    // Severity increases as available fuel decreases.
    if (reading.value <= thresholds.critical)
    {
        result.severity = Severity::Critical;
    }
    else if (reading.value <= thresholds.error)
    {
        result.severity = Severity::Error;
    }
    else if (reading.value <= thresholds.warning)
    {
        result.severity = Severity::Warning;
    }
    else
    {
        result.severity = Severity::Normal;
    }
}

/*============================================================================
 * End of File
 *===========================================================================*/
