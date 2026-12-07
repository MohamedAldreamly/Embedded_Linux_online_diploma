
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : SystemConfig.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the centralized configuration parameters and compile-time
 *     constants used by the system components.
 *
 * Responsibilities:
 *     - Define sensor measurement ranges.
 *     - Define diagnostic severity thresholds.
 *     - Define ACC control and recovery parameters.
 *     - Define system execution timing.
 *     - Define simulation, dashboard, and logger capacities.
 *     - Provide structured system configuration.
 *
 * Dependencies:
 *     - <chrono>
 *     - <cstddef>
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file SystemConfig.hpp
 * @brief Centralized system configuration and compile-time constants.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef SYSTEM_CONFIG_HPP
#define SYSTEM_CONFIG_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include <chrono>
#include <cstddef>

/*============================================================================
 * System Configuration Constants
 *===========================================================================*/

/**
 * @namespace Config
 * @brief Contains system-wide compile-time configuration constants.
 *
 * @details
 * Centralizes measurement ranges, diagnostic thresholds, control
 * parameters, system timing, and storage capacities.
 *
 * Constants are defined using inline constexpr to provide type safety
 * and consistent definitions across translation units.
 */
namespace Config
{
    /*========================================================================
     * Sensor Measurement Ranges
     *=======================================================================*/

    // Vehicle Speed [km/h]
    inline constexpr double SPEED_MIN{0.0};   ///< Minimum valid speed.
    inline constexpr double SPEED_MAX{220.0}; ///< Maximum valid speed.

    // Radar Distance [m]
    inline constexpr double RADAR_MIN{0.0};   ///< Minimum valid distance.
    inline constexpr double RADAR_MAX{150.0}; ///< Maximum valid distance.

    // Engine Temperature [deg C]
    inline constexpr double ENGINE_TEMP_MIN{0.0};
    inline constexpr double ENGINE_TEMP_MAX{150.0};

    // Battery Charge [%]
    inline constexpr double BATTERY_CHARGE_MIN{0.0};
    inline constexpr double BATTERY_CHARGE_MAX{100.0};

    // Battery Temperature [deg C]
    inline constexpr double BATTERY_TEMP_MIN{-40.0};
    inline constexpr double BATTERY_TEMP_MAX{100.0};

    // Fuel Level [%]
    inline constexpr double FUEL_MIN{0.0};
    inline constexpr double FUEL_MAX{100.0};

    /*========================================================================
     * Diagnostic Severity Thresholds
     *=======================================================================*/

    /**
     * @name Speed Thresholds
     * @brief Diagnostic thresholds for excessive vehicle speed.
     *
     * Normal   : speed <= 100
     * Warning  : 100 < speed <= 120
     * Error    : 120 < speed < 150
     * Critical : speed >= 150
     */
    /// @{
    inline constexpr double SPEED_WARNING{100.0};
    inline constexpr double SPEED_ERROR{120.0};
    inline constexpr double SPEED_CRITICAL{150.0};
    /// @}

    /**
     * @name Radar Distance Thresholds
     * @brief Diagnostic thresholds for unsafe obstacle proximity.
     *
     * Normal   : distance > 50
     * Warning  : 30 < distance <= 50
     * Error    : 10 < distance <= 30
     * Critical : distance <= 10
     */
    /// @{
    inline constexpr double RADAR_WARNING{50.0};
    inline constexpr double RADAR_ERROR{30.0};
    inline constexpr double RADAR_CRITICAL{10.0};
    /// @}

    /**
     * @name Engine Temperature Thresholds
     * @brief Diagnostic thresholds for engine overheating.
     *
     * Normal   : temperature < 95
     * Warning  : 95 <= temperature < 105
     * Error    : 105 <= temperature < 115
     * Critical : temperature >= 115
     */
    /// @{
    inline constexpr double ENGINE_TEMP_WARNING{95.0};
    inline constexpr double ENGINE_TEMP_ERROR{105.0};
    inline constexpr double ENGINE_TEMP_CRITICAL{115.0};
    /// @}

    /**
     * @name Battery Charge Thresholds
     * @brief Diagnostic thresholds for insufficient battery charge.
     *
     * Normal   : charge > 30
     * Warning  : 15 < charge <= 30
     * Error    : 5 < charge <= 15
     * Critical : charge <= 5
     */
    /// @{
    inline constexpr double BATTERY_CHARGE_WARNING{30.0};
    inline constexpr double BATTERY_CHARGE_ERROR{15.0};
    inline constexpr double BATTERY_CHARGE_CRITICAL{5.0};
    /// @}

    /**
     * @name Battery Temperature Thresholds
     * @brief Diagnostic thresholds for battery overheating.
     *
     * Normal   : temperature < 40
     * Warning  : 40 <= temperature < 50
     * Error    : 50 <= temperature < 60
     * Critical : temperature >= 60
     */
    /// @{
    inline constexpr double BATTERY_TEMP_WARNING{40.0};
    inline constexpr double BATTERY_TEMP_ERROR{50.0};
    inline constexpr double BATTERY_TEMP_CRITICAL{60.0};
    /// @}

    /**
     * @name Fuel Level Thresholds
     * @brief Diagnostic thresholds for insufficient fuel level.
     *
     * Normal   : fuel > 25
     * Warning  : 10 < fuel <= 25
     * Error    : 5 < fuel <= 10
     * Critical : fuel <= 5
     */
    /// @{
    inline constexpr double FUEL_WARNING{25.0};
    inline constexpr double FUEL_ERROR{10.0};
    inline constexpr double FUEL_CRITICAL{5.0};
    /// @}

    /*========================================================================
     * Control Configuration
     *=======================================================================*/

    /**
     * @brief Configured corrective speed target and upper limit in km/h.
     *
     * @note Used by ReduceSpeed and LimitSpeed control actions.
     *       It must not be interpreted as an acceleration request.
     */
    inline constexpr double CONTROL_SPEED_LIMIT{100.0};

    /**
     * @brief Number of consecutive clear cycles required for recovery.
     *
     * @note Latched stopping protections require an explicit safe reset.
     */
    inline constexpr unsigned int RECOVERY_CYCLES{2};

    /*========================================================================
     * System Timing
     *=======================================================================*/

    /**
     * @brief Nominal duration of one system execution cycle.
     *
     * @note Defines the nominal scheduling period rather than
     *       a guaranteed hard real-time deadline.
     */
    inline constexpr std::chrono::milliseconds CYCLE_PERIOD{1000};

    /*========================================================================
     * Simulation Configuration
     *=======================================================================*/

    /**
     * @brief Maximum number of predefined simulation scenarios.
     */
    inline constexpr std::size_t MAX_SCENARIOS{5};

    /**
     * @brief Maximum number of telemetry samples per scenario.
     */
    inline constexpr std::size_t MAX_SCENARIO_SAMPLES{20};

    /*========================================================================
     * Dashboard Configuration
     *=======================================================================*/

    /**
     * @brief Maximum number of historical readings per telemetry signal.
     *
     * @details
     * The history capacity matches the maximum scenario sample count.
     * Historical readings are reset at scenario boundaries.
     */
    inline constexpr std::size_t DASHBOARD_HISTORY_SIZE{
        MAX_SCENARIO_SAMPLES};

    /*========================================================================
     * Logger Configuration
     *=======================================================================*/

    /**
     * @brief Maximum number of pending events in the logger buffer.
     *
     * @details
     * The logger uses a fixed-capacity circular buffer.
     * When the buffer is full, the oldest pending event is overwritten
     * and the dropped-event counter is incremented.
     */
    inline constexpr std::size_t LOG_BUFFER_CAPACITY{50};

} // namespace Config

/*============================================================================
 * Configuration Data Structures
 *===========================================================================*/

/**
 * @struct MeasurementRange
 * @brief Defines the permitted measurement range of a signal.
 *
 * @details
 * Used by sensor components to validate incoming raw measurements.
 * Both minimum and maximum boundaries are inclusive.
 *
 * @note The minimum value must not exceed the maximum value.
 */
struct MeasurementRange
{
    double min{}; ///< Minimum permitted measurement.
    double max{}; ///< Maximum permitted measurement.
};

/**
 * @struct DiagnosticThresholds
 * @brief Defines diagnostic severity thresholds for a signal.
 *
 * @details
 * Used by the Diagnostics component to classify valid measurements
 * into Normal, Warning, Error, and Critical severity levels.
 *
 * @note Comparison direction and boundary inclusion depend on
 *       the corresponding signal type.
 *
 * @warning These thresholds must only be applied to valid readings.
 */
struct DiagnosticThresholds
{
    double warning{};  ///< Warning threshold.
    double error{};    ///< Error threshold.
    double critical{}; ///< Critical threshold.
};

/**
 * @struct SensorConfig
 * @brief Contains the configuration of an individual telemetry signal.
 *
 * @details
 * Combines measurement validity limits with diagnostic severity
 * thresholds.
 *
 * @see MeasurementRange
 * @see DiagnosticThresholds
 */
struct SensorConfig
{
    MeasurementRange range{};          ///< Measurement validity limits.
    DiagnosticThresholds thresholds{}; ///< Diagnostic severity boundaries.
};

/**
 * @struct ControlConfig
 * @brief Contains ACC control and protection recovery parameters.
 *
 * @details
 * Defines the configured corrective speed target and the number
 * of consecutive clear cycles required for protection recovery.
 *
 * @note Latched stopping protections require an explicit safe reset.
 */
struct ControlConfig
{
    double speedLimit{
        Config::CONTROL_SPEED_LIMIT}; ///< Corrective speed target in km/h.

    unsigned int recoveryCycles{
        Config::RECOVERY_CYCLES}; ///< Required consecutive clear cycles.
};

/**
 * @struct SystemConfig
 * @brief Centralized configuration container for the entire system.
 *
 * @details
 * Contains measurement ranges and diagnostic thresholds for all
 * six telemetry signals, ACC parameters, and system execution timing.
 *
 * Default values are initialized from the compile-time constants
 * defined in namespace Config.
 *
 * The system components receive their required configuration
 * through constant references.
 *
 * @note The main application configuration is owned by SystemData
 *       as a read-only object.
 *
 * @see SensorConfig
 * @see ControlConfig
 * @see SystemData
 */
struct SystemConfig
{
    /*========================================================================
     * Telemetry Signal Configuration
     *=======================================================================*/

    /**
     * @brief Vehicle speed configuration in km/h.
     */
    SensorConfig speed{
        {Config::SPEED_MIN,
         Config::SPEED_MAX},
        {Config::SPEED_WARNING,
         Config::SPEED_ERROR,
         Config::SPEED_CRITICAL}};

    /**
     * @brief Radar distance configuration in meters.
     */
    SensorConfig radarDistance{
        {Config::RADAR_MIN,
         Config::RADAR_MAX},
        {Config::RADAR_WARNING,
         Config::RADAR_ERROR,
         Config::RADAR_CRITICAL}};

    /**
     * @brief Engine temperature configuration in degrees Celsius.
     */
    SensorConfig engineTemperature{
        {Config::ENGINE_TEMP_MIN,
         Config::ENGINE_TEMP_MAX},
        {Config::ENGINE_TEMP_WARNING,
         Config::ENGINE_TEMP_ERROR,
         Config::ENGINE_TEMP_CRITICAL}};

    /**
     * @brief Battery charge configuration in percent.
     */
    SensorConfig batteryCharge{
        {Config::BATTERY_CHARGE_MIN,
         Config::BATTERY_CHARGE_MAX},
        {Config::BATTERY_CHARGE_WARNING,
         Config::BATTERY_CHARGE_ERROR,
         Config::BATTERY_CHARGE_CRITICAL}};

    /**
     * @brief Battery temperature configuration in degrees Celsius.
     */
    SensorConfig batteryTemperature{
        {Config::BATTERY_TEMP_MIN,
         Config::BATTERY_TEMP_MAX},
        {Config::BATTERY_TEMP_WARNING,
         Config::BATTERY_TEMP_ERROR,
         Config::BATTERY_TEMP_CRITICAL}};

    /**
     * @brief Fuel level configuration in percent.
     */
    SensorConfig fuelLevel{
        {Config::FUEL_MIN,
         Config::FUEL_MAX},
        {Config::FUEL_WARNING,
         Config::FUEL_ERROR,
         Config::FUEL_CRITICAL}};

    /*========================================================================
     * Control Configuration
     *=======================================================================*/

    /**
     * @brief Adaptive Cruise Control configuration.
     */
    ControlConfig control{};

    /*========================================================================
     * System Execution Timing
     *=======================================================================*/

    /**
     * @brief Nominal system execution period in milliseconds.
     */
    std::chrono::milliseconds cyclePeriod{
        Config::CYCLE_PERIOD};
};

/*============================================================================
 * End of File
 *===========================================================================*/

#endif // SYSTEM_CONFIG_HPP
