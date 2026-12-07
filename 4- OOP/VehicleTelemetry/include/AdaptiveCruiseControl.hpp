
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : AdaptiveCruiseControl.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.2.0
 * Language     : C++17
 *
 * Description:
 *     Defines the adaptive cruise control component responsible
 *     for corrective decision-making, priority arbitration,
 *     and dynamic protection management.
 *
 * Responsibilities:
 *     - Evaluate diagnostic results.
 *     - Determine corrective control actions.
 *     - Handle invalid and unavailable sensor readings.
 *     - Resolve simultaneous corrective requirements.
 *     - Maintain active protection requirements.
 *     - Support automatic protection escalation and de-escalation.
 *     - Maintain latched emergency braking protection.
 *     - Evaluate corrective speed target achievement.
 *     - Publish the final corrective control command.
 *
 * Dependencies:
 *     - CommonTypes.hpp
 *     - SystemConfig.hpp
 *
 * Design Reference:
 *     SADD V1.0 with revised ACC protection policy V1.2.
 *
 ******************************************************************************/

/**
 * @file AdaptiveCruiseControl.hpp
 * @brief Dynamic corrective control and protection management.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.2.0
 */

#ifndef ADAPTIVE_CRUISE_CONTROL_HPP
#define ADAPTIVE_CRUISE_CONTROL_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "CommonTypes.hpp"
#include "SystemConfig.hpp"

/*============================================================================
 * Class Definition
 *===========================================================================*/

/**
 * @class AdaptiveCruiseControl
 * @brief Manages corrective control decisions and protection states.
 *
 * @details
 * Evaluates all diagnostic results during each execution cycle
 * and selects the highest-priority corrective requirement.
 *
 * Non-latched protections follow the current diagnostic conditions
 * and may automatically escalate, de-escalate, or clear.
 *
 * Emergency braking remains latched until an explicit safe reset
 * or an independent simulation scenario reset.
 *
 * Active protection is maintained independently of the published
 * corrective command, allowing corrective commands to be reissued
 * whenever the active speed target is violated.
 *
 * @note The component does not own its referenced system data.
 * @note Corrective commands never request vehicle acceleration.
 * @note No dynamic memory allocation is required by this component.
 *
 * @warning This component is intended for software simulation only.
 *          It is not a certified automotive safety controller.
 *
 * @see DiagnosticReport
 * @see ControlCommand
 * @see ControlState
 * @see ControlConfig
 */
class AdaptiveCruiseControl
{
private:
    /*========================================================================
     * External Data References
     *=======================================================================*/

    /**
     * @brief Read-only reference to the current diagnostic report.
     *
     * @details
     * Provides access to all six telemetry diagnostic results.
     */
    const DiagnosticReport &report;

    /**
     * @brief Read-only reference to the current vehicle speed.
     *
     * @details
     * Used to evaluate corrective speed target achievement
     * and emergency protection reset conditions.
     */
    const SensorReading &speed;

    /**
     * @brief Read-only reference to control configuration.
     *
     * @details
     * Provides the configured corrective speed limit.
     */
    const ControlConfig &config;

    /**
     * @brief Non-owning reference to the published control command.
     *
     * @details
     * Stores the corrective command required during the current
     * execution cycle.
     */
    ControlCommand &output;

    /*========================================================================
     * Internal Protection State
     *=======================================================================*/

    /**
     * @brief Currently active protection requirement.
     *
     * @details
     * Stores the corrective action, target speed, and triggering
     * signal independently of the published output command.
     *
     * Non-latched protection follows current diagnostic conditions.
     * Emergency protection remains latched until explicitly reset.
     *
     * @note Target achievement does not automatically release
     *       an existing protection requirement.
     */
    ControlCommand activeProtection{};

    /**
     * @brief Current protection state.
     *
     * @details
     * Supported operational states are:
     *     - Normal.
     *     - ProtectionActive.
     *     - LatchedProtection.
     */
    ControlState state{ControlState::Normal};

    /*========================================================================
     * Corrective Decision Functions
     *=======================================================================*/

    /**
     * @brief Determines the corrective action for one diagnostic result.
     *
     * @param[in] result Current diagnostic result.
     *
     * @return Corrective command required by the evaluated signal.
     *
     * @note Does not modify internal protection state.
     */
    ControlCommand determineAction(
        const DiagnosticResult &result) const;

    /**
     * @brief Handles invalid or unavailable telemetry signals.
     *
     * @param[in] signal Type of the affected telemetry signal.
     *
     * @return Corrective command defined by the signal failure policy.
     *
     * @note Essential signal failures require a controlled stop.
     */
    ControlCommand handleInvalidReading(
        SignalType signal) const;

    /*========================================================================
     * Priority Resolution
     *=======================================================================*/

    /**
     * @brief Returns the numerical priority of a corrective action.
     *
     * @param[in] action Corrective action to evaluate.
     *
     * @return Numerical priority from 0 to 3.
     *
     * @note Higher values represent stronger corrective actions.
     */
    int getActionPriority(
        ControlAction action) const;

    /**
     * @brief Selects the stronger of two corrective commands.
     *
     * @param[in] current Currently selected corrective command.
     * @param[in] candidate Newly evaluated corrective command.
     *
     * @return Selected corrective command.
     *
     * @details
     * Resolves conflicts using action priority, target speed,
     * and deterministic action tie-breaking rules.
     */
    ControlCommand resolvePriority(
        const ControlCommand &current,
        const ControlCommand &candidate) const;

    /*========================================================================
     * Protection Management
     *=======================================================================*/

    /**
     * @brief Updates the active protection and protection state.
     *
     * @param[in] candidate Strongest current corrective requirement.
     *
     * @details
     * Non-latched protections are updated directly according
     * to current diagnostic conditions.
     *
     * Previously latched emergency protection is preserved
     * until explicitly reset.
     *
     * @post Active protection and state are updated.
     */
    void updateProtectionState(
        const ControlCommand &candidate);

    /**
     * @brief Checks emergency protection recovery conditions.
     *
     * @return true if the diagnostic reset conditions are satisfied.
     * @return false otherwise.
     *
     * @note This function is used only for emergency protection reset.
     * @note Does not modify internal protection state.
     */
    bool canRecover() const;

    /**
     * @brief Checks whether the active corrective target is achieved.
     *
     * @return true if no protection is active or the current valid
     *         speed satisfies the active speed target.
     * @return false otherwise.
     *
     * @note Invalid or unavailable speed cannot satisfy an active target.
     * @note Target achievement does not release active protection.
     */
    bool isTargetAchieved() const;

public:
    /*========================================================================
     * Constructor
     *=======================================================================*/

    /**
     * @brief Constructs the adaptive cruise control component.
     *
     * @param[in] report Centralized diagnostic report.
     * @param[in] speed Current processed vehicle speed.
     * @param[in] config Control configuration.
     * @param[out] output Centralized corrective command.
     *
     * @pre All referenced objects must outlive this component.
     * @pre Control configuration parameters must be valid.
     *
     * @post Data references are initialized.
     * @post Initial protection state is Normal.
     */
    AdaptiveCruiseControl(
        const DiagnosticReport &report,
        const SensorReading &speed,
        const ControlConfig &config,
        ControlCommand &output);

    /*========================================================================
     * Public Control Interface
     *=======================================================================*/

    /**
     * @brief Executes one corrective control evaluation cycle.
     *
     * @details
     * Evaluates all diagnostic results, selects the strongest
     * corrective requirement, updates protection state,
     * and publishes the required corrective command.
     *
     * @pre Diagnostic results and speed represent the current cycle.
     *
     * @post The published command reflects current protection
     *       requirements and target achievement.
     */
    void evaluate();

    /**
     * @brief Attempts to release latched emergency protection.
     *
     * @return true if emergency protection is successfully released.
     * @return false if reset conditions are not satisfied.
     *
     * @pre Diagnostic results and speed represent the current cycle.
     *
     * @note Requires a valid zero-speed reading.
     * @note Requires cleared essential hazards and no current
     *       corrective control requirement.
     * @note A rejected reset does not modify protection state.
     */
    bool resetProtection();

    /**
     * @brief Resets protection between independent simulation scenarios.
     *
     * @post Active protection is cleared.
     * @post Published output is cleared.
     * @post Protection state is Normal.
     *
     * @warning Intended exclusively for simulation scenario boundaries.
     *          Bypasses normal emergency reset conditions.
     */
    void resetScenario();

    /**
     * @brief Returns the current protection state.
     *
     * @return Current ControlState value.
     */
    ControlState getState() const;
};

/*============================================================================
 * End of File
 *===========================================================================*/

#endif // ADAPTIVE_CRUISE_CONTROL_HPP
