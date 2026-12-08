
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : CommonTypes.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.2.0
 * Language     : C++17
 *
 * Description:
 *     Defines the shared data types used throughout the vehicle
 *     telemetry and diagnostic system.
 *
 * Responsibilities:
 *     - Define sensor identifiers and signal types.
 *     - Define raw and processed telemetry structures.
 *     - Define diagnostic results and reports.
 *     - Define corrective control commands and states.
 *     - Define simulation scenarios and execution states.
 *     - Define logging events and subsystem status.
 *
 * Design Reference:
 *     SADD V1.0 with revised ACC protection policy V1.2.
 *
 ******************************************************************************/

/**
 * @file CommonTypes.hpp
 * @brief Centralized shared system data types.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.2.0
 */

#ifndef COMMON_TYPES_HPP
#define COMMON_TYPES_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include <cstdint>
#include <cstddef>
#include <array>
#include <optional>
#include <chrono>
#include <string>

/*============================================================================
 * Sensor Identification
 *===========================================================================*/

/**
 * @brief Unique identifier assigned to a physical sensor.
 */
using SensorID = std::uint16_t;

/*============================================================================
 * Enumeration Definitions
 *===========================================================================*/

/**
 * @brief Supported vehicle telemetry signals.
 */
enum class SignalType : std::uint8_t
{
    Speed,
    RadarDistance,
    EngineTemperature,
    BatteryCharge,
    BatteryTemperature,
    FuelLevel
};

/**
 * @brief Validation status of a sensor reading.
 */
enum class ReadingStatus : std::uint8_t
{
    Valid,
    Invalid,
    Unavailable
};

/**
 * @brief Diagnostic severity of a valid telemetry reading.
 */
enum class Severity : std::uint8_t
{
    Normal,
    Warning,
    Error,
    Critical
};

/**
 * @brief Supported corrective control actions.
 */
enum class ControlAction : std::uint8_t
{
    NoAction,
    ReduceSpeed,
    LimitSpeed,
    ControlledStop,
    EmergencyBrake
};

/**
 * @brief Current ACC protection state.
 *
 * @note Emergency braking is the only latched protection.
 */
enum class ControlState : std::uint8_t
{
    Normal,
    ProtectionActive,
    LatchedProtection
};

/**
 * @brief Supported deterministic simulation scenarios.
 */
enum class ScenarioType : std::uint8_t
{
    SpeedReduction,
    SpeedLimitation,
    ControlledStop,
    EmergencyBraking,
    MultipleFaults
};

/**
 * @brief Current simulation engine execution status.
 */
enum class ScenarioStatus : std::uint8_t
{
    Ready,
    Running,
    Completed
};

/**
 * @brief Overall vehicle system execution status.
 */
enum class SystemStatus : std::uint8_t
{
    Ready,
    Running,
    Completed,
    Stopped,
    Failed
};

/**
 * @brief Importance level of a logging event.
 */
enum class LogLevel : std::uint8_t
{
    Info,
    Warning,
    Error,
    Critical
};

/**
 * @brief Logical source of a logging event.
 */
enum class LogSource : std::uint8_t
{
    Vehicle,
    Simulation,
    Sensors,
    Diagnostics,
    ACC,
    Logger
};

/*============================================================================
 * Sensor Reading Structures
 *===========================================================================*/

/**
 * @struct RawReading
 * @brief Represents an unprocessed sensor measurement.
 */
struct RawReading
{
    /// Raw measurement value.
    double value{0.0};

    /// Indicates whether the measurement is available.
    bool available{false};
};

/**
 * @struct SensorReading
 * @brief Represents a validated sensor measurement.
 *
 * @note The status field must be checked before using the value.
 */
struct SensorReading
{
    /// Processed measurement value.
    double value{0.0};

    /// Measurement validation status.
    ReadingStatus status{ReadingStatus::Unavailable};
};

/*============================================================================
 * Centralized Telemetry Structures
 *===========================================================================*/

/**
 * @struct RawTelemetryData
 * @brief Contains all unprocessed vehicle telemetry signals.
 */
struct RawTelemetryData
{
    RawReading speed{};

    RawReading radarDistance{};

    RawReading engineTemperature{};

    RawReading batteryCharge{};

    RawReading batteryTemperature{};

    RawReading fuelLevel{};
};

/**
 * @struct ProcessedTelemetryData
 * @brief Contains all validated vehicle telemetry signals.
 */
struct ProcessedTelemetryData
{
    SensorReading speed{};

    SensorReading radarDistance{};

    SensorReading engineTemperature{};

    SensorReading batteryCharge{};

    SensorReading batteryTemperature{};

    SensorReading fuelLevel{};
};

/*============================================================================
 * Diagnostic Structures
 *===========================================================================*/

/**
 * @struct DiagnosticResult
 * @brief Represents the diagnostic evaluation of one signal.
 *
 * @note Severity is unavailable when the reading is invalid
 *       or unavailable.
 */
struct DiagnosticResult
{
    /// Identifier of the associated sensor.
    SensorID sensorID{0};

    /// Type of the evaluated telemetry signal.
    SignalType signalType{SignalType::Speed};

    /// Validation status of the evaluated reading.
    ReadingStatus status{ReadingStatus::Unavailable};

    /// Optional diagnostic severity.
    std::optional<Severity> severity{};
};

/**
 * @struct DiagnosticReport
 * @brief Contains diagnostic results for all six telemetry signals.
 *
 * @details
 * Result ordering:
 *     0 - Speed
 *     1 - Radar distance
 *     2 - Engine temperature
 *     3 - Battery charge
 *     4 - Battery temperature
 *     5 - Fuel level
 */
struct DiagnosticReport
{
    std::array<DiagnosticResult, 6> results{};
};

/*============================================================================
 * Corrective Control Structures
 *===========================================================================*/

/**
 * @struct ControlCommand
 * @brief Represents a corrective control requirement.
 *
 * @note NoAction does not require a target speed or reason.
 */
struct ControlCommand
{
    /// Requested corrective control action.
    ControlAction action{ControlAction::NoAction};

    /// Optional corrective speed target in km/h.
    std::optional<double> targetSpeed{};

    /// Optional signal responsible for the corrective action.
    std::optional<SignalType> reason{};
};

/*============================================================================
 * Logging Structures
 *===========================================================================*/

/**
 * @struct LogEvent
 * @brief Represents a complete system logging event.
 */
struct LogEvent
{
    /// Time at which the event was generated.
    std::chrono::system_clock::time_point timestamp{
        std::chrono::system_clock::now()};

    /// Global execution cycle associated with the event.
    std::uint64_t cycleID{0};

    /// Importance level of the event.
    LogLevel level{LogLevel::Info};

    /// Logical source of the event.
    LogSource source{LogSource::Vehicle};

    /// Human-readable event description.
    std::string message{};
};

/**
 * @struct LoggerStatus
 * @brief Snapshot of the logging subsystem status.
 */
struct LoggerStatus
{
    /// Indicates whether the logging file is currently usable.
    bool healthy{false};

    /// Number of events waiting to be written.
    std::size_t pendingEvents{0};

    /// Total number of rejected or overwritten events.
    std::uint64_t droppedEvents{0};
};

/*============================================================================
 * End of File
 *===========================================================================*/

#endif // COMMON_TYPES_HPP
