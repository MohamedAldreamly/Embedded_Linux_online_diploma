
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Vehicle.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements centralized system coordination, component
 *     initialization, cyclic execution, logging integration,
 *     scenario management, and system shutdown.
 *
 * Responsibilities:
 *     - Establish component data dependencies.
 *     - Execute the complete telemetry processing pipeline.
 *     - Coordinate independent simulation scenarios.
 *     - Manage periodic execution scheduling.
 *     - Collect system logging events.
 *     - Present system information through Dashboard.
 *     - Handle system lifecycle transitions.
 *
 * Dependencies:
 *     - Vehicle.hpp
 *     - <chrono>
 *     - <thread>
 *     - <iostream>
 *     - <sstream>
 *     - <string>
 *     - <iomanip>
 *     - <cmath>
 *     - <exception>
 *
 * Design Reference:
 *     SADD V1.0 with revised ACC protection policy V1.2.
 *
 ******************************************************************************/

/**
 * @file Vehicle.cpp
 * @brief Implementation of the central system coordinator.
 */

#include "Vehicle.hpp"

#include <chrono>
#include <thread>
#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <exception>

/*============================================================================
 * Internal Logging Utilities
 *===========================================================================*/

namespace
{

    constexpr const char *LOG_FILE_PATH =
        "logs/vehicle_telemetry.log";

    const char *toString(ScenarioType scenario)
    {
        switch (scenario)
        {
        case ScenarioType::SpeedReduction:
            return "SpeedReduction";

        case ScenarioType::SpeedLimitation:
            return "SpeedLimitation";

        case ScenarioType::ControlledStop:
            return "ControlledStop";

        case ScenarioType::EmergencyBraking:
            return "EmergencyBraking";

        case ScenarioType::MultipleFaults:
            return "MultipleFaults";
        }

        return "UnknownScenario";
    }

    const char *toString(ReadingStatus status)
    {
        switch (status)
        {
        case ReadingStatus::Valid:
            return "Valid";

        case ReadingStatus::Invalid:
            return "Invalid";

        case ReadingStatus::Unavailable:
            return "Unavailable";
        }

        return "Unknown";
    }

    const char *toString(Severity severity)
    {
        switch (severity)
        {
        case Severity::Normal:
            return "Normal";

        case Severity::Warning:
            return "Warning";

        case Severity::Error:
            return "Error";

        case Severity::Critical:
            return "Critical";
        }

        return "Unknown";
    }

    const char *toString(SignalType signal)
    {
        switch (signal)
        {
        case SignalType::Speed:
            return "Speed";

        case SignalType::RadarDistance:
            return "RadarDistance";

        case SignalType::EngineTemperature:
            return "EngineTemperature";

        case SignalType::BatteryCharge:
            return "BatteryCharge";

        case SignalType::BatteryTemperature:
            return "BatteryTemperature";

        case SignalType::FuelLevel:
            return "FuelLevel";
        }

        return "UnknownSignal";
    }

    const char *toString(ControlAction action)
    {
        switch (action)
        {
        case ControlAction::NoAction:
            return "NoAction";

        case ControlAction::ReduceSpeed:
            return "ReduceSpeed";

        case ControlAction::LimitSpeed:
            return "LimitSpeed";

        case ControlAction::ControlledStop:
            return "ControlledStop";

        case ControlAction::EmergencyBrake:
            return "EmergencyBrake";
        }

        return "UnknownAction";
    }

    const char *toString(ControlState state)
    {
        switch (state)
        {
        case ControlState::Normal:
            return "Normal";

        case ControlState::ProtectionActive:
            return "ProtectionActive";

        case ControlState::LatchedProtection:
            return "LatchedProtection";

        default:
            return "UnknownState";
        }
    }

    const char *toString(SystemStatus status)
    {
        switch (status)
        {
        case SystemStatus::Ready:
            return "Ready";

        case SystemStatus::Running:
            return "Running";

        case SystemStatus::Completed:
            return "Completed";

        case SystemStatus::Stopped:
            return "Stopped";

        case SystemStatus::Failed:
            return "Failed";
        }

        return "UnknownStatus";
    }

    /*============================================================================
     * Logging Severity Utilities
     *===========================================================================*/

    LogLevel toLogLevel(Severity severity)
    {
        switch (severity)
        {
        case Severity::Normal:
            return LogLevel::Info;

        case Severity::Warning:
            return LogLevel::Warning;

        case Severity::Error:
            return LogLevel::Error;

        case Severity::Critical:
            return LogLevel::Critical;
        }

        return LogLevel::Error;
    }

    int getLogPriority(LogLevel level)
    {
        switch (level)
        {
        case LogLevel::Info:
            return 0;

        case LogLevel::Warning:
            return 1;

        case LogLevel::Error:
            return 2;

        case LogLevel::Critical:
            return 3;
        }

        return 2;
    }

    LogLevel selectLogLevel(
        LogLevel current,
        LogLevel candidate)
    {
        return getLogPriority(candidate) >
                       getLogPriority(current)
                   ? candidate
                   : current;
    }

    /*============================================================================
     * Telemetry Formatting
     *===========================================================================*/

    void appendReading(
        std::ostringstream &message,
        const char *name,
        const SensorReading &reading,
        const char *unit)
    {
        message
            << name
            << '=';

        if (reading.status == ReadingStatus::Valid &&
            std::isfinite(reading.value))
        {
            message
                << reading.value
                << ' '
                << unit;
        }
        else
        {
            message << "N/A";
        }

        message
            << '('
            << toString(reading.status)
            << ") ";
    }

    /*============================================================================
     * Logging Submission
     *===========================================================================*/

    void submitEvent(
        Logger &logger,
        std::uint64_t cycleID,
        LogLevel level,
        LogSource source,
        const std::string &message)
    {
        const bool accepted = logger.log({std::chrono::system_clock::now(),
                                          cycleID,
                                          level,
                                          source,
                                          message});

        if (!accepted)
        {
            std::cerr
                << "[LOGGER] Event rejected at cycle "
                << cycleID
                << '\n';
        }
    }

} // Anonymous namespace

/*============================================================================
 * Constructor
 *===========================================================================*/

Vehicle::Vehicle()

    : data{},

      simulation{
          data.rawData},

      speedSensor{
          data.rawData.speed,
          data.processedData.speed,
          data.config.speed.range},

      radarSensor{
          data.rawData.radarDistance,
          data.processedData.radarDistance,
          data.config.radarDistance.range},

      temperatureSensor{
          data.rawData.engineTemperature,
          data.processedData.engineTemperature,
          data.config.engineTemperature.range},

      battery{
          data.rawData.batteryCharge,
          data.rawData.batteryTemperature,
          data.processedData.batteryCharge,
          data.processedData.batteryTemperature,
          data.config.batteryCharge.range,
          data.config.batteryTemperature.range},

      fuelSensor{
          data.rawData.fuelLevel,
          data.processedData.fuelLevel,
          data.config.fuelLevel.range},

      sensors{
          &speedSensor,
          &radarSensor,
          &temperatureSensor,
          &battery,
          &fuelSensor},

      diagnostics{
          data.processedData,
          data.diagnosticReport,
          data.config},

      acc{
          data.diagnosticReport,
          data.processedData.speed,
          data.config.control,
          data.controlCommand},

      logger{
          Logger::getInstance()},

      dashboard{
          data.processedData,
          data.diagnosticReport,
          data.controlCommand}
{
}

/*============================================================================
 * System Initialization
 *===========================================================================*/

bool Vehicle::initialize()
{
    // Prevent initialization during an existing system session.
    if (initialized)
    {
        return false;
    }

    // Validate mandatory execution configuration.
    if (data.config.cyclePeriod.count() <= 0 ||
        !std::isfinite(data.config.control.speedLimit) ||
        data.config.control.speedLimit < 0.0 ||
        data.config.control.speedLimit >
            data.config.speed.range.max)
    {
        status = SystemStatus::Failed;

        std::cerr
            << "[SYSTEM] Invalid execution configuration.\n";

        return false;
    }

    // Restore the initial system lifecycle state.
    cycleID = 0;

    status = SystemStatus::Ready;

    // Clear runtime data without replacing referenced objects.
    data.rawData = {};

    data.processedData = {};

    data.diagnosticReport = {};

    data.controlCommand = {};

    simulation.reset();

    acc.resetScenario();

    dashboard.resetHistory();

    // Logging failure is treated as a degraded subsystem,
    // rather than a mandatory simulation initialization failure.
    const bool loggingReady =
        logger.initialize(LOG_FILE_PATH);

    if (!loggingReady)
    {
        std::cerr
            << "[LOGGER] Initialization failed. "
            << "Simulation will continue in degraded mode.\n";
    }

    initialized = true;

    submitEvent(
        logger,
        cycleID,
        LogLevel::Info,
        LogSource::Vehicle,
        "Vehicle telemetry system initialized.");

    submitEvent(
        logger,
        cycleID,
        LogLevel::Info,
        LogSource::Simulation,
        std::string{"Scenario started: "} +
            toString(simulation.getCurrentScenario()));

    if (!logger.flush() && loggingReady)
    {
        std::cerr
            << "[LOGGER] Initial persistence attempt failed.\n";
    }

    return true;
}

/*============================================================================
 * Sensor Processing
 *===========================================================================*/

void Vehicle::processSensors()
{
    // Runtime polymorphism selects the appropriate derived
    // sensor processing function for each registered object.
    for (Sensor *sensor : sensors)
    {
        sensor->process();
    }
}

/*============================================================================
 * System Log Collection
 *===========================================================================*/

void Vehicle::collectLogEvents()
{
    std::ostringstream message;

    message
        << std::fixed
        << std::setprecision(1);

    message
        << "Scenario="
        << toString(simulation.getCurrentScenario())
        << " | Telemetry: ";

    /*========================================================================
     * Processed Telemetry
     *=======================================================================*/

    appendReading(
        message,
        "Speed",
        data.processedData.speed,
        "km/h");

    appendReading(
        message,
        "Radar",
        data.processedData.radarDistance,
        "m");

    appendReading(
        message,
        "EngineTemp",
        data.processedData.engineTemperature,
        "C");

    appendReading(
        message,
        "BatteryCharge",
        data.processedData.batteryCharge,
        "%");

    appendReading(
        message,
        "BatteryTemp",
        data.processedData.batteryTemperature,
        "C");

    appendReading(
        message,
        "Fuel",
        data.processedData.fuelLevel,
        "%");

    /*========================================================================
     * Diagnostic Results
     *=======================================================================*/

    LogLevel eventLevel{LogLevel::Info};

    message << "| Diagnostics: ";

    for (const DiagnosticResult &result :
         data.diagnosticReport.results)
    {
        message
            << '['
            << result.sensorID
            << ':'
            << toString(result.signalType)
            << '=';

        if (result.status == ReadingStatus::Valid &&
            result.severity.has_value())
        {
            const Severity severity =
                result.severity.value();

            message << toString(severity);

            eventLevel = selectLogLevel(
                eventLevel,
                toLogLevel(severity));
        }
        else
        {
            message
                << toString(result.status)
                << "/NoSeverity";

            eventLevel = selectLogLevel(
                eventLevel,
                LogLevel::Error);
        }

        message << "] ";
    }

    /*========================================================================
     * Corrective Control Command
     *=======================================================================*/

    const ControlCommand &command =
        data.controlCommand;

    message
        << "| ACC: State="
        << toString(acc.getState())
        << ", Action="
        << toString(command.action)
        << ", Target=";

    if (command.targetSpeed.has_value())
    {
        message
            << command.targetSpeed.value()
            << " km/h";
    }
    else
    {
        message << "N/A";
    }

    message << ", Reason=";

    if (command.reason.has_value())
    {
        message
            << toString(command.reason.value());
    }
    else
    {
        message << "N/A";
    }

    /*========================================================================
     * Overall Event Severity
     *=======================================================================*/

    switch (command.action)
    {
    case ControlAction::EmergencyBrake:

        eventLevel = selectLogLevel(
            eventLevel,
            LogLevel::Critical);

        break;

    case ControlAction::ControlledStop:

        eventLevel = selectLogLevel(
            eventLevel,
            LogLevel::Error);

        break;

    case ControlAction::ReduceSpeed:
    case ControlAction::LimitSpeed:

        eventLevel = selectLogLevel(
            eventLevel,
            LogLevel::Warning);

        break;

    case ControlAction::NoAction:

        break;
    }

    // Latched emergency protection remains significant even
    // when zero speed causes the current command to be NoAction.
    if (acc.getState() ==
        ControlState::LatchedProtection)
    {
        eventLevel = LogLevel::Critical;
    }

    /*========================================================================
     * Event Submission
     *=======================================================================*/

    submitEvent(
        logger,
        cycleID,
        eventLevel,
        LogSource::Vehicle,
        message.str());
}

/*============================================================================
 * Dashboard Update
 *===========================================================================*/

void Vehicle::updateDashboard()
{
    dashboard.display(
        simulation.getCurrentScenario(),
        cycleID,
        acc.getState(),
        status,
        logger.getStatus());
}

/*============================================================================
 * Complete System Execution Cycle
 *===========================================================================*/

void Vehicle::executeCycle()
{
    ++cycleID;

    /*========================================================================
     * Stage 1: Simulation Data Generation
     *=======================================================================*/

    const ScenarioType previousScenario =
        simulation.getCurrentScenario();

    simulation.read();

    const ScenarioType currentScenario =
        simulation.getCurrentScenario();

    /*========================================================================
     * Stage 2: Independent Scenario Management
     *=======================================================================*/

    if (previousScenario != currentScenario)
    {
        submitEvent(
            logger,
            cycleID - 1,
            LogLevel::Info,
            LogSource::Simulation,
            std::string{"Scenario completed: "} +
                toString(previousScenario));

        // Clear previous processed data without modifying
        // the newly published raw telemetry sample.
        data.processedData = {};

        data.diagnosticReport = {};

        // Independent scenarios must not inherit a previous
        // emergency latch or telemetry history.
        acc.resetScenario();

        dashboard.resetHistory();

        submitEvent(
            logger,
            cycleID,
            LogLevel::Info,
            LogSource::Simulation,
            std::string{"Scenario started: "} +
                toString(currentScenario));
    }

    /*========================================================================
     * Stage 3: Sensor Processing
     *=======================================================================*/

    processSensors();

    /*========================================================================
     * Stage 4: Diagnostic Evaluation
     *=======================================================================*/

    diagnostics.evaluate();

    /*========================================================================
     * Stage 5: Corrective Control Evaluation
     *=======================================================================*/

    acc.evaluate();

    /*========================================================================
     * Stage 6: System Event Collection
     *=======================================================================*/

    collectLogEvents();

    /*========================================================================
     * Stage 7: Completion Detection
     *=======================================================================*/

    // The final sample has already passed through every
    // processing component before completion is declared.
    if (simulation.getStatus() ==
        ScenarioStatus::Completed)
    {
        status = SystemStatus::Completed;

        submitEvent(
            logger,
            cycleID,
            LogLevel::Info,
            LogSource::Simulation,
            std::string{"Scenario completed: "} +
                toString(currentScenario));

        submitEvent(
            logger,
            cycleID,
            LogLevel::Info,
            LogSource::Vehicle,
            "All simulation samples processed successfully.");
    }

    /*========================================================================
     * Stage 8: Logging Persistence
     *=======================================================================*/

    const bool previouslyHealthy =
        logger.getStatus().healthy;

    const bool flushed = logger.flush();

    const bool currentlyHealthy =
        logger.getStatus().healthy;

    // Report logging health transitions without recursively
    // submitting additional events to a failing logger.
    if (previouslyHealthy && !flushed)
    {
        std::cerr
            << "[LOGGER] Persistence failed. "
            << "Pending events retained.\n";
    }
    else if (!previouslyHealthy && currentlyHealthy)
    {
        std::cerr
            << "[LOGGER] Logging connection recovered.\n";
    }

    /*========================================================================
     * Stage 9: Dashboard Presentation
     *=======================================================================*/

    updateDashboard();
}

/*============================================================================
 * Periodic System Execution
 *===========================================================================*/

void Vehicle::run()
{
    if (!initialized ||
        status != SystemStatus::Ready)
    {
        std::cerr
            << "[SYSTEM] Run rejected. "
            << "System is not ready.\n";

        return;
    }

    status = SystemStatus::Running;

    using Clock = std::chrono::steady_clock;

    auto nextDeadline = Clock::now();

    const auto cyclePeriod =
        std::chrono::duration_cast<Clock::duration>(
            data.config.cyclePeriod);

    try
    {
        submitEvent(
            logger,
            cycleID,
            LogLevel::Info,
            LogSource::Vehicle,
            "System execution started.");

        while (status == SystemStatus::Running &&
               simulation.getStatus() !=
                   ScenarioStatus::Completed)
        {
            // Execute one complete telemetry sample.
            executeCycle();

            // Avoid unnecessary waiting after the final cycle.
            if (status != SystemStatus::Running)
            {
                break;
            }

            // Maintain absolute scheduling deadlines to avoid
            // accumulating normal processing-time drift.
            nextDeadline += cyclePeriod;

            const auto currentTime = Clock::now();

            // Avoid rapid catch-up cycles when an execution
            // deadline has already been missed.
            if (nextDeadline <= currentTime)
            {
                const auto missedPeriods =
                    (currentTime - nextDeadline) /
                        cyclePeriod +
                    1;

                nextDeadline +=
                    cyclePeriod * missedPeriods;

                submitEvent(
                    logger,
                    cycleID,
                    LogLevel::Warning,
                    LogSource::Vehicle,
                    "Execution deadline missed; "
                    "schedule adjusted.");
            }

            // Suspend the current thread until the next deadline.
            // No additional execution thread is created.
            std::this_thread::sleep_until(
                nextDeadline);
        }
    }
    catch (const std::exception &error)
    {
        status = SystemStatus::Failed;

        std::cerr
            << "[SYSTEM] Execution failure: "
            << error.what()
            << '\n';
    }
    catch (...)
    {
        status = SystemStatus::Failed;

        std::cerr
            << "[SYSTEM] Unknown execution failure.\n";
    }
}

/*============================================================================
 * System Shutdown
 *===========================================================================*/

void Vehicle::shutdown()
{
    if (!initialized)
    {
        return;
    }

    // Preserve successful completion and failure information.
    if (status == SystemStatus::Running ||
        status == SystemStatus::Ready)
    {
        status = SystemStatus::Stopped;
    }

    submitEvent(
        logger,
        cycleID,
        status == SystemStatus::Failed
            ? LogLevel::Error
            : LogLevel::Info,
        LogSource::Vehicle,
        std::string{"System shutdown. Final status: "} +
            toString(status));

    /*========================================================================
     * Bounded Logging Recovery Attempts
     *=======================================================================*/

    constexpr unsigned int MAX_FLUSH_ATTEMPTS{3};

    for (unsigned int attempt = 0;
         attempt < MAX_FLUSH_ATTEMPTS;
         ++attempt)
    {
        if (logger.flush())
        {
            break;
        }
    }

    // Logger::close() performs one final persistence attempt.
    const bool loggingClosed = logger.close();

    const LoggerStatus finalLoggerStatus =
        logger.getStatus();

    initialized = false;

    /*========================================================================
     * Final Execution Summary
     *=======================================================================*/

    std::cout
        << "\n"
        << "============================================\n"
        << "          SYSTEM EXECUTION SUMMARY\n"
        << "============================================\n"

        << "Final status    : "
        << toString(status)
        << '\n'

        << "Total cycles    : "
        << cycleID
        << '\n'

        << "Pending events  : "
        << finalLoggerStatus.pendingEvents
        << '\n'

        << "Dropped events  : "
        << finalLoggerStatus.droppedEvents
        << '\n'

        << "Log file        : "
        << LOG_FILE_PATH
        << '\n'

        << "Logging closed  : "
        << (loggingClosed ? "YES" : "FAILED")
        << '\n'

        << "============================================\n";

    if (!loggingClosed ||
        finalLoggerStatus.pendingEvents > 0)
    {
        std::cerr
            << "[LOGGER] Shutdown completed with "
            << "unwritten events or file errors.\n";
    }
}

/*============================================================================
 * System Status Access
 *===========================================================================*/

SystemStatus Vehicle::getStatus() const
{
    return status;
}

/*============================================================================
 * End of File
 *===========================================================================*/
