
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Dashboard.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements terminal-based telemetry visualization,
 *     diagnostic presentation, historical trend display,
 *     and system status reporting.
 *
 * Responsibilities:
 *     - Initialize dashboard data references.
 *     - Maintain circular telemetry history.
 *     - Format telemetry and diagnostic information.
 *     - Display corrective control commands.
 *     - Display scenario and logging status.
 *     - Generate complete terminal dashboard frames.
 *
 * Dependencies:
 *     - Dashboard.hpp
 *     - <iostream>
 *     - <iomanip>
 *     - <sstream>
 *     - <string>
 *     - <algorithm>
 *     - <cmath>
 *     - <cstdlib>
 *     - <unistd.h>
 *
 * Design Reference:
 *     SADD V1.0 with revised ACC protection policy V1.2.
 *
 ******************************************************************************/

/**
 * @file Dashboard.cpp
 * @brief Implementation of the terminal telemetry dashboard.
 */

#include "Dashboard.hpp"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <algorithm>
#include <cmath>
#include <cstdlib>

#include <unistd.h>

/*============================================================================
 * Internal Dashboard Utilities
 *===========================================================================*/

namespace
{

    /*============================================================================
     * Terminal Formatting
     *===========================================================================*/

    constexpr const char *RESET = "\033[0m";
    constexpr const char *GREEN = "\033[32m";
    constexpr const char *YELLOW = "\033[33m";
    constexpr const char *RED = "\033[31m";
    constexpr const char *CYAN = "\033[36m";
    constexpr const char *BOLD = "\033[1m";

    /**
     * @brief Checks whether terminal formatting is supported.
     */
    bool supportsANSI()
    {
        const char *terminal = std::getenv("TERM");

        return ::isatty(STDOUT_FILENO) != 0 &&
               terminal != nullptr &&
               std::string{terminal} != "dumb" &&
               std::getenv("NO_COLOR") == nullptr;
    }

    /**
     * @brief Returns a terminal escape sequence when supported.
     */
    const char *ansi(const char *sequence)
    {
        return supportsANSI() ? sequence : "";
    }

    /**
     * @brief Clears the terminal before displaying a new frame.
     */
    void clearTerminal()
    {
        if (supportsANSI())
        {
            std::cout << "\033[2J\033[H";
        }
    }

    /**
     * @brief Prints a horizontal dashboard separator.
     */
    void printSeparator()
    {
        std::cout << std::string(76, '=') << '\n';
    }

    /*============================================================================
     * Signal Metadata
     *===========================================================================*/

    struct SignalMetadata
    {
        const char *name;
        const char *unit;

        double minimum;
        double maximum;
    };

    constexpr std::array<SignalMetadata, 6> SIGNALS{{{"Vehicle Speed",
                                                      "km/h",
                                                      Config::SPEED_MIN,
                                                      Config::SPEED_MAX},
                                                     {"Radar Distance",
                                                      "m",
                                                      Config::RADAR_MIN,
                                                      Config::RADAR_MAX},
                                                     {"Engine Temperature",
                                                      "C",
                                                      Config::ENGINE_TEMP_MIN,
                                                      Config::ENGINE_TEMP_MAX},
                                                     {"Battery Charge",
                                                      "%",
                                                      Config::BATTERY_CHARGE_MIN,
                                                      Config::BATTERY_CHARGE_MAX},
                                                     {"Battery Temperature",
                                                      "C",
                                                      Config::BATTERY_TEMP_MIN,
                                                      Config::BATTERY_TEMP_MAX},
                                                     {"Fuel Level",
                                                      "%",
                                                      Config::FUEL_MIN,
                                                      Config::FUEL_MAX}}};

    /**
     * @brief Creates an ordered view of the six telemetry readings.
     *
     * @note The returned pointers are non-owning.
     */
    std::array<const SensorReading *, 6> getReadings(
        const ProcessedTelemetryData &telemetry)
    {
        return {
            &telemetry.speed,
            &telemetry.radarDistance,
            &telemetry.engineTemperature,
            &telemetry.batteryCharge,
            &telemetry.batteryTemperature,
            &telemetry.fuelLevel};
    }

    /*============================================================================
     * Enumeration Formatting
     *===========================================================================*/

    const char *toString(ReadingStatus status)
    {
        switch (status)
        {
        case ReadingStatus::Valid:
            return "VALID";

        case ReadingStatus::Invalid:
            return "INVALID";

        case ReadingStatus::Unavailable:
            return "UNAVAILABLE";
        }

        return "UNKNOWN";
    }

    const char *toString(Severity severity)
    {
        switch (severity)
        {
        case Severity::Normal:
            return "NORMAL";

        case Severity::Warning:
            return "WARNING";

        case Severity::Error:
            return "ERROR";

        case Severity::Critical:
            return "CRITICAL";
        }

        return "UNKNOWN";
    }

    const char *toString(SignalType signal)
    {
        switch (signal)
        {
        case SignalType::Speed:
            return "Vehicle Speed";

        case SignalType::RadarDistance:
            return "Radar Distance";

        case SignalType::EngineTemperature:
            return "Engine Temperature";

        case SignalType::BatteryCharge:
            return "Battery Charge";

        case SignalType::BatteryTemperature:
            return "Battery Temperature";

        case SignalType::FuelLevel:
            return "Fuel Level";
        }

        return "Unknown Signal";
    }

    const char *toString(ControlAction action)
    {
        switch (action)
        {
        case ControlAction::NoAction:
            return "NO ACTION";

        case ControlAction::ReduceSpeed:
            return "REDUCE SPEED";

        case ControlAction::LimitSpeed:
            return "LIMIT SPEED";

        case ControlAction::ControlledStop:
            return "CONTROLLED STOP";

        case ControlAction::EmergencyBrake:
            return "EMERGENCY BRAKE";
        }

        return "UNKNOWN";
    }

    const char *toString(ControlState state)
    {
        switch (state)
        {
        case ControlState::Normal:
            return "NORMAL";

        case ControlState::ProtectionActive:
            return "PROTECTION ACTIVE";

        case ControlState::LatchedProtection:
            return "LATCHED PROTECTION";

        default:
            return "UNKNOWN";
        }
    }

    const char *toString(ScenarioType scenario)
    {
        switch (scenario)
        {
        case ScenarioType::SpeedReduction:
            return "Speed Reduction";

        case ScenarioType::SpeedLimitation:
            return "Speed Limitation";

        case ScenarioType::ControlledStop:
            return "Controlled Stop";

        case ScenarioType::EmergencyBraking:
            return "Emergency Braking";

        case ScenarioType::MultipleFaults:
            return "Multiple Faults";
        }

        return "Unknown Scenario";
    }

    const char *toString(SystemStatus status)
    {
        switch (status)
        {
        case SystemStatus::Ready:
            return "READY";

        case SystemStatus::Running:
            return "RUNNING";

        case SystemStatus::Completed:
            return "COMPLETED";

        case SystemStatus::Stopped:
            return "STOPPED";

        case SystemStatus::Failed:
            return "FAILED";
        }

        return "UNKNOWN";
    }

    /*============================================================================
     * Color Selection
     *===========================================================================*/

    const char *severityColor(Severity severity)
    {
        switch (severity)
        {
        case Severity::Normal:
            return GREEN;

        case Severity::Warning:
            return YELLOW;

        case Severity::Error:
        case Severity::Critical:
            return RED;
        }

        return RESET;
    }

    const char *controlColor(ControlAction action)
    {
        switch (action)
        {
        case ControlAction::NoAction:
            return GREEN;

        case ControlAction::ReduceSpeed:
        case ControlAction::LimitSpeed:
            return YELLOW;

        case ControlAction::ControlledStop:
        case ControlAction::EmergencyBrake:
            return RED;
        }

        return RESET;
    }

    const char *stateColor(ControlState state)
    {
        switch (state)
        {
        case ControlState::Normal:
            return GREEN;

        case ControlState::ProtectionActive:
            return YELLOW;

        case ControlState::LatchedProtection:
            return RED;

        default:
            return RESET;
        }
    }

    /*============================================================================
     * Reading Formatting
     *===========================================================================*/

    std::string formatValue(
        double value,
        int precision = 1)
    {
        std::ostringstream formatted;

        formatted
            << std::fixed
            << std::setprecision(precision)
            << value;

        return formatted.str();
    }

    bool isDisplayable(
        const SensorReading &reading)
    {
        return reading.status == ReadingStatus::Valid &&
               std::isfinite(reading.value);
    }

    /*============================================================================
     * ASCII Visualization
     *===========================================================================*/

    constexpr std::size_t BAR_WIDTH{20};

    constexpr std::size_t TREND_LEVELS{8};

    /**
     * @brief Normalizes a measurement to the interval [0, 1].
     */
    double normalize(
        double value,
        const SignalMetadata &metadata)
    {
        if (!std::isfinite(value) ||
            metadata.maximum <= metadata.minimum)
        {
            return 0.0;
        }

        const double normalized =
            (value - metadata.minimum) /
            (metadata.maximum - metadata.minimum);

        return std::clamp(normalized, 0.0, 1.0);
    }

    /**
     * @brief Creates an ASCII magnitude bar.
     */
    std::string makeBar(
        const SensorReading &reading,
        const SignalMetadata &metadata)
    {
        if (!isDisplayable(reading))
        {
            return "[" +
                   std::string(BAR_WIDTH, '?') +
                   "]";
        }

        const double normalized =
            normalize(reading.value, metadata);

        const std::size_t filled =
            static_cast<std::size_t>(
                std::lround(normalized * BAR_WIDTH));

        return "[" +
               std::string(filled, '#') +
               std::string(BAR_WIDTH - filled, '.') +
               "]";
    }

    /**
     * @brief Converts a valid historical reading into a trend character.
     *
     * @note '?' represents invalid or unavailable historical data.
     */
    char makeTrendCharacter(
        const SensorReading &reading,
        const SignalMetadata &metadata)
    {
        if (!isDisplayable(reading))
        {
            return '?';
        }

        constexpr char symbols[] = "12345678";

        const double normalized =
            normalize(reading.value, metadata);

        const std::size_t level =
            static_cast<std::size_t>(
                std::lround(
                    normalized * (TREND_LEVELS - 1)));

        return symbols[level];
    }

} // Anonymous namespace

/*============================================================================
 * Constructor
 *===========================================================================*/

Dashboard::Dashboard(
    const ProcessedTelemetryData &telemetry,
    const DiagnosticReport &report,
    const ControlCommand &command)
    : telemetry{telemetry},
      report{report},
      command{command}
{
}

/*============================================================================
 * Telemetry History Management
 *===========================================================================*/

void Dashboard::updateHistory()
{
    const auto readings = getReadings(telemetry);

    // Store all signals at the same historical sample position.
    for (std::size_t i = 0; i < readings.size(); ++i)
    {
        history[i][writeIndex] = *readings[i];
    }

    // Reuse history storage after reaching its capacity.
    writeIndex =
        (writeIndex + 1) %
        Config::DASHBOARD_HISTORY_SIZE;

    if (sampleCount < Config::DASHBOARD_HISTORY_SIZE)
    {
        ++sampleCount;
    }
}

/*============================================================================
 * Current Telemetry Display
 *===========================================================================*/

void Dashboard::displayTelemetry() const
{
    std::cout
        << ansi(CYAN)
        << ansi(BOLD)
        << "\nCURRENT TELEMETRY\n"
        << ansi(RESET);

    printSeparator();

    const auto readings = getReadings(telemetry);

    for (std::size_t i = 0; i < readings.size(); ++i)
    {
        const SensorReading &reading = *readings[i];

        const SignalMetadata &metadata = SIGNALS[i];

        const DiagnosticResult &result = report.results[i];

        std::string measurement{"N/A"};

        if (isDisplayable(reading))
        {
            measurement =
                formatValue(reading.value) +
                " " +
                metadata.unit;
        }

        const char *color = RESET;

        if (!isDisplayable(reading))
        {
            color = RED;
        }
        else if (result.severity.has_value())
        {
            color = severityColor(
                result.severity.value());
        }

        std::cout
            << std::left
            << std::setw(23)
            << metadata.name

            << std::setw(15)
            << measurement

            << ansi(color)
            << makeBar(reading, metadata)
            << ansi(RESET)

            << "  "
            << toString(reading.status)
            << '\n';
    }
}

/*============================================================================
 * Historical Telemetry Display
 *===========================================================================*/

void Dashboard::displayTrends() const
{
    std::cout
        << ansi(CYAN)
        << ansi(BOLD)
        << "\nTELEMETRY HISTORY\n"
        << ansi(RESET);

    printSeparator();

    std::cout
        << "Samples retained: "
        << sampleCount
        << " / "
        << Config::DASHBOARD_HISTORY_SIZE
        << '\n';

    std::cout
        << "Oldest -> Newest | "
        << "1=Low, 8=High, ?=Missing\n\n";

    constexpr std::size_t capacity =
        Config::DASHBOARD_HISTORY_SIZE;

    // Recover chronological order after circular wraparound.
    const std::size_t oldestIndex =
        (writeIndex + capacity - sampleCount) %
        capacity;

    for (std::size_t signal = 0;
         signal < SIGNALS.size();
         ++signal)
    {
        const SignalMetadata &metadata =
            SIGNALS[signal];

        std::cout
            << std::left
            << std::setw(23)
            << metadata.name
            << '[';

        for (std::size_t sample = 0;
             sample < sampleCount;
             ++sample)
        {
            const std::size_t index =
                (oldestIndex + sample) %
                capacity;

            std::cout << makeTrendCharacter(
                history[signal][index],
                metadata);
        }

        for (std::size_t unused = sampleCount;
             unused < capacity;
             ++unused)
        {
            std::cout << '.';
        }

        std::cout << "]\n";
    }
}

/*============================================================================
 * Diagnostic Results Display
 *===========================================================================*/

void Dashboard::displayDiagnostics() const
{
    std::cout
        << ansi(CYAN)
        << ansi(BOLD)
        << "\nDIAGNOSTIC REPORT\n"
        << ansi(RESET);

    printSeparator();

    std::cout
        << std::left
        << std::setw(12) << "Sensor ID"
        << std::setw(25) << "Signal"
        << std::setw(17) << "Status"
        << "Severity\n";

    std::cout << std::string(76, '-') << '\n';

    for (const DiagnosticResult &result :
         report.results)
    {
        std::cout
            << std::left

            << std::setw(12)
            << result.sensorID

            << std::setw(25)
            << toString(result.signalType)

            << std::setw(17)
            << toString(result.status);

        // Never interpret missing severity as a normal condition.
        if (result.status != ReadingStatus::Valid)
        {
            std::cout
                << ansi(RED)
                << "N/A"
                << ansi(RESET);
        }
        else if (!result.severity.has_value())
        {
            std::cout
                << ansi(RED)
                << "MISSING"
                << ansi(RESET);
        }
        else
        {
            const Severity severity =
                result.severity.value();

            std::cout
                << ansi(severityColor(severity))
                << toString(severity)
                << ansi(RESET);
        }

        std::cout << '\n';
    }
}

/*============================================================================
 * Corrective Control Display
 *===========================================================================*/

void Dashboard::displayControlCommand() const
{
    std::cout
        << ansi(CYAN)
        << ansi(BOLD)
        << "\nCORRECTIVE CONTROL COMMAND\n"
        << ansi(RESET);

    printSeparator();

    std::cout
        << std::left
        << std::setw(23)
        << "Action"

        << ansi(controlColor(command.action))
        << toString(command.action)
        << ansi(RESET)
        << '\n';

    std::cout
        << std::setw(23)
        << "Target Speed";

    if (command.targetSpeed.has_value())
    {
        std::cout
            << formatValue(
                   command.targetSpeed.value())
            << " km/h\n";
    }
    else
    {
        std::cout << "N/A\n";
    }

    std::cout
        << std::setw(23)
        << "Reason";

    if (command.reason.has_value())
    {
        std::cout
            << toString(command.reason.value())
            << '\n';
    }
    else
    {
        std::cout << "N/A\n";
    }
}

/*============================================================================
 * Public Dashboard Interface
 *===========================================================================*/

void Dashboard::display(
    ScenarioType scenario,
    std::uint64_t cycleID,
    ControlState controlState,
    SystemStatus systemStatus,
    const LoggerStatus &loggerStatus)
{
    // Preserve the current sample before rendering history.
    updateHistory();

    clearTerminal();

    // Preserve the caller's stream formatting settings.
    const auto originalFlags = std::cout.flags();

    const auto originalPrecision =
        std::cout.precision();

    const auto originalFill =
        std::cout.fill();

    /*========================================================================
     * Dashboard Header
     *=======================================================================*/

    printSeparator();

    std::cout
        << ansi(CYAN)
        << ansi(BOLD)
        << "       VEHICLE TELEMETRY AND DIAGNOSTIC SYSTEM\n"
        << ansi(RESET);

    std::cout
        << "              SOFTWARE SIMULATION V1.0\n";

    printSeparator();

    std::cout
        << std::left

        << std::setw(23)
        << "Scenario"
        << toString(scenario)
        << '\n'

        << std::setw(23)
        << "Global Cycle"
        << cycleID
        << '\n'

        << std::setw(23)
        << "System Status"
        << toString(systemStatus)
        << '\n'

        << std::setw(23)
        << "ACC State"

        << ansi(stateColor(controlState))
        << toString(controlState)
        << ansi(RESET)
        << '\n';

    /*========================================================================
     * Dashboard Sections
     *=======================================================================*/

    displayTelemetry();

    displayTrends();

    displayDiagnostics();

    displayControlCommand();

    // NoAction does not necessarily mean that ACC is unprotected.
    if (command.action == ControlAction::NoAction &&
        controlState == ControlState::ProtectionActive)
    {
        std::cout
            << ansi(YELLOW)
            << "Active protection retained; "
            << "no correction currently required.\n"
            << ansi(RESET);
    }

    if (controlState == ControlState::LatchedProtection)
    {
        std::cout
            << ansi(RED)
            << "Emergency protection is latched.\n"
            << ansi(RESET);
    }

    /*========================================================================
     * Logging Subsystem Status
     *=======================================================================*/

    std::cout
        << ansi(CYAN)
        << ansi(BOLD)
        << "\nLOGGING SUBSYSTEM\n"
        << ansi(RESET);

    printSeparator();

    std::cout
        << std::setw(23)
        << "Logger Status"

        << ansi(
               loggerStatus.healthy ? GREEN : RED)

        << (loggerStatus.healthy ? "ONLINE" : "DEGRADED")

        << ansi(RESET)
        << '\n';

    std::cout
        << std::setw(23)
        << "Pending Events"
        << loggerStatus.pendingEvents
        << '\n'

        << std::setw(23)
        << "Dropped Events"

        << ansi(
               loggerStatus.droppedEvents > 0 ? YELLOW : GREEN)

        << loggerStatus.droppedEvents
        << ansi(RESET)
        << '\n';

    printSeparator();

    /*========================================================================
     * Stream State Restoration
     *=======================================================================*/

    std::cout.flags(originalFlags);

    std::cout.precision(originalPrecision);

    std::cout.fill(originalFill);

    std::cout.flush();
}

/*============================================================================
 * History Reset
 *===========================================================================*/

void Dashboard::resetHistory()
{
    history = {};

    writeIndex = 0;

    sampleCount = 0;
}

/*============================================================================
 * End of File
 *===========================================================================*/
