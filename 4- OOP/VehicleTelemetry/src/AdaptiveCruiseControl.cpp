
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : AdaptiveCruiseControl.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.2.0
 * Language     : C++17
 *
 * Description:
 *     Implements corrective decision-making, priority arbitration,
 *     dynamic protection management, and emergency protection reset.
 *
 * Responsibilities:
 *     - Evaluate individual diagnostic control requirements.
 *     - Handle invalid and unavailable telemetry signals.
 *     - Resolve simultaneous corrective commands.
 *     - Escalate and de-escalate non-latched protection.
 *     - Maintain latched emergency braking protection.
 *     - Evaluate corrective speed target achievement.
 *     - Publish the final corrective control command.
 *
 * Dependencies:
 *     - AdaptiveCruiseControl.hpp
 *     - <cmath>
 *
 * Design Reference:
 *     SADD V1.0 with revised ACC protection policy V1.2.
 *
 ******************************************************************************/

/**
 * @file AdaptiveCruiseControl.cpp
 * @brief Implementation of dynamic corrective control.
 */

#include "AdaptiveCruiseControl.hpp"

#include <cmath>

/*============================================================================
 * Constructor
 *===========================================================================*/

AdaptiveCruiseControl::AdaptiveCruiseControl(
    const DiagnosticReport &report,
    const SensorReading &speed,
    const ControlConfig &config,
    ControlCommand &output)
    : report{report},
      speed{speed},
      config{config},
      output{output}
{
}

/*============================================================================
 * Action Priority
 *===========================================================================*/

int AdaptiveCruiseControl::getActionPriority(
    ControlAction action) const
{
    switch (action)
    {
    case ControlAction::EmergencyBrake:
        return 3;

    case ControlAction::ControlledStop:
        return 2;

    case ControlAction::ReduceSpeed:
    case ControlAction::LimitSpeed:
        return 1;

    case ControlAction::NoAction:
        return 0;
    }

    return 0;
}

/*============================================================================
 * Invalid Reading Handling
 *===========================================================================*/

ControlCommand AdaptiveCruiseControl::handleInvalidReading(
    SignalType signal) const
{
    switch (signal)
    {
    case SignalType::Speed:
    case SignalType::RadarDistance:
    case SignalType::EngineTemperature:

        // Essential telemetry is unavailable.
        // Request a controlled stop.

        return {
            ControlAction::ControlledStop,
            0.0,
            signal};

    case SignalType::BatteryCharge:
    case SignalType::BatteryTemperature:
    case SignalType::FuelLevel:

        // Non-essential signal failures are reported
        // through the diagnostic subsystem.

        return {};
    }

    return {};
}

/*============================================================================
 * Corrective Decision Making
 *===========================================================================*/

ControlCommand AdaptiveCruiseControl::determineAction(
    const DiagnosticResult &result) const
{
    // Invalid, unavailable, or inconsistent diagnostic inputs
    // are evaluated using the signal failure policy.

    if (result.status != ReadingStatus::Valid ||
        !result.severity.has_value())
    {
        return handleInvalidReading(result.signalType);
    }

    const Severity severity = result.severity.value();

    // Normal and warning conditions do not independently
    // require corrective control actions.

    if (severity == Severity::Normal ||
        severity == Severity::Warning)
    {
        return {};
    }

    switch (result.signalType)
    {
        /*====================================================================
         * Vehicle Speed
         *===================================================================*/

    case SignalType::Speed:

        if (severity == Severity::Critical)
        {
            return {
                ControlAction::LimitSpeed,
                config.speedLimit,
                result.signalType};
        }

        if (severity == Severity::Error)
        {
            return {
                ControlAction::ReduceSpeed,
                config.speedLimit,
                result.signalType};
        }

        return {};

        /*====================================================================
         * Radar Distance
         *===================================================================*/

    case SignalType::RadarDistance:

        if (severity == Severity::Critical)
        {
            return {
                ControlAction::EmergencyBrake,
                0.0,
                result.signalType};
        }

        if (severity == Severity::Error)
        {
            return {
                ControlAction::ReduceSpeed,
                config.speedLimit,
                result.signalType};
        }

        return {};

        /*====================================================================
         * Engine and Battery Temperature
         *===================================================================*/

    case SignalType::EngineTemperature:
    case SignalType::BatteryTemperature:

        if (severity == Severity::Critical)
        {
            return {
                ControlAction::ControlledStop,
                0.0,
                result.signalType};
        }

        if (severity == Severity::Error)
        {
            return {
                ControlAction::ReduceSpeed,
                config.speedLimit,
                result.signalType};
        }

        return {};

        /*====================================================================
         * Battery Charge
         *===================================================================*/

    case SignalType::BatteryCharge:

        if (severity == Severity::Critical)
        {
            return {
                ControlAction::ControlledStop,
                0.0,
                result.signalType};
        }

        // Warning and error conditions are diagnostic alerts only.

        return {};

        /*====================================================================
         * Fuel Level
         *===================================================================*/

    case SignalType::FuelLevel:

        // Fuel level does not directly generate corrective
        // speed control commands.

        return {};
    }

    return {};
}

/*============================================================================
 * Priority Resolution
 *===========================================================================*/

ControlCommand AdaptiveCruiseControl::resolvePriority(
    const ControlCommand &current,
    const ControlCommand &candidate) const
{
    const int currentPriority =
        getActionPriority(current.action);

    const int candidatePriority =
        getActionPriority(candidate.action);

    // Select the command with the highest action priority.

    if (candidatePriority > currentPriority)
    {
        return candidate;
    }

    if (candidatePriority < currentPriority)
    {
        return current;
    }

    // Equal priorities are resolved using the tighter speed target.

    if (current.targetSpeed.has_value() &&
        candidate.targetSpeed.has_value())
    {
        if (candidate.targetSpeed.value() <
            current.targetSpeed.value())
        {
            return candidate;
        }

        if (candidate.targetSpeed.value() >
            current.targetSpeed.value())
        {
            return current;
        }
    }

    // Prefer LimitSpeed over ReduceSpeed when both actions
    // have equal priority and identical speed targets.

    if (current.action == ControlAction::ReduceSpeed &&
        candidate.action == ControlAction::LimitSpeed &&
        current.targetSpeed == candidate.targetSpeed)
    {
        return candidate;
    }

    // Preserve the existing command in all remaining tie cases.

    return current;
}

/*============================================================================
 * Emergency Recovery Condition Evaluation
 *===========================================================================*/

bool AdaptiveCruiseControl::canRecover() const
{
    for (const DiagnosticResult &result : report.results)
    {
        // Emergency protection cannot be released while
        // another corrective control requirement exists.

        if (determineAction(result).action !=
            ControlAction::NoAction)
        {
            return false;
        }

        switch (result.signalType)
        {
        case SignalType::Speed:
        case SignalType::RadarDistance:
        case SignalType::EngineTemperature:

            // Essential telemetry must be valid and normal
            // before releasing emergency protection.

            if (result.status != ReadingStatus::Valid ||
                !result.severity.has_value() ||
                result.severity.value() != Severity::Normal)
            {
                return false;
            }

            break;

        case SignalType::BatteryCharge:
        case SignalType::BatteryTemperature:
        case SignalType::FuelLevel:

            // Diagnostic-only conditions do not independently
            // prevent emergency protection reset.

            break;
        }
    }

    return true;
}

/*============================================================================
 * Corrective Target Evaluation
 *===========================================================================*/

bool AdaptiveCruiseControl::isTargetAchieved() const
{
    // An inactive protection does not require correction.

    if (activeProtection.action == ControlAction::NoAction)
    {
        return true;
    }

    // An invalid speed cannot satisfy a corrective target.

    if (speed.status != ReadingStatus::Valid ||
        !std::isfinite(speed.value) ||
        speed.value < 0.0)
    {
        return false;
    }

    // Every active corrective command must contain
    // a valid target speed.

    if (!activeProtection.targetSpeed.has_value())
    {
        return false;
    }

    const double targetSpeed =
        activeProtection.targetSpeed.value();

    if (!std::isfinite(targetSpeed) ||
        targetSpeed < 0.0)
    {
        return false;
    }

    // A speed equal to or below the configured target
    // satisfies the current corrective requirement.

    return speed.value <= targetSpeed;
}

/*============================================================================
 * Dynamic Protection State Management
 *===========================================================================*/

void AdaptiveCruiseControl::updateProtectionState(
    const ControlCommand &candidate)
{
    // Emergency braking is the only latched protection.
    // Preserve it until an explicit safe reset is performed.

    if (activeProtection.action ==
        ControlAction::EmergencyBrake)
    {
        state = ControlState::LatchedProtection;

        return;
    }

    // All non-latched protections follow current diagnostics.
    // This allows immediate escalation, de-escalation,
    // and release when corrective requirements change.

    activeProtection = candidate;

    switch (activeProtection.action)
    {
    case ControlAction::EmergencyBrake:

        state = ControlState::LatchedProtection;

        break;

    case ControlAction::ControlledStop:
    case ControlAction::ReduceSpeed:
    case ControlAction::LimitSpeed:

        state = ControlState::ProtectionActive;

        break;

    case ControlAction::NoAction:

        state = ControlState::Normal;

        break;
    }
}

/*============================================================================
 * Emergency Protection Reset
 *===========================================================================*/

bool AdaptiveCruiseControl::resetProtection()
{
    // Manual reset is only applicable to latched
    // emergency braking protection.

    if (state != ControlState::LatchedProtection ||
        activeProtection.action !=
            ControlAction::EmergencyBrake)
    {
        return false;
    }

    // Emergency protection requires a valid zero-speed reading
    // before an explicit reset can be accepted.

    if (speed.status != ReadingStatus::Valid ||
        !std::isfinite(speed.value) ||
        speed.value != 0.0)
    {
        return false;
    }

    // Reject reset while any required diagnostic condition
    // remains unresolved.

    if (!canRecover())
    {
        return false;
    }

    // Release emergency protection.

    activeProtection = {};
    output = {};

    state = ControlState::Normal;

    return true;
}

/*============================================================================
 * Simulation Scenario Reset
 *===========================================================================*/

void AdaptiveCruiseControl::resetScenario()
{
    // Independent simulation scenarios must not inherit
    // protection state from previous scenarios.

    activeProtection = {};
    output = {};

    state = ControlState::Normal;
}

/*============================================================================
 * Protection State Access
 *===========================================================================*/

ControlState AdaptiveCruiseControl::getState() const
{
    return state;
}

/*============================================================================
 * Public Control Evaluation
 *===========================================================================*/

void AdaptiveCruiseControl::evaluate()
{
    // Begin the current cycle without a corrective requirement.

    ControlCommand bestCommand{};

    // Evaluate every diagnostic result independently.

    for (const DiagnosticResult &result : report.results)
    {
        const ControlCommand candidate =
            determineAction(result);

        // Retain the strongest current corrective requirement.

        bestCommand = resolvePriority(
            bestCommand,
            candidate);
    }

    // Defensive consistency check for the independently
    // referenced vehicle speed reading.

    if (speed.status != ReadingStatus::Valid ||
        !std::isfinite(speed.value) ||
        speed.value < 0.0)
    {
        bestCommand = resolvePriority(
            bestCommand,
            handleInvalidReading(SignalType::Speed));
    }

    // Update dynamic protection according to current conditions.

    updateProtectionState(bestCommand);

    // Publish a corrective command only when the active
    // protection target has not been achieved.

    if (isTargetAchieved())
    {
        output = {};
    }
    else
    {
        output = activeProtection;
    }
}

/*============================================================================
 * End of File
 *===========================================================================*/
