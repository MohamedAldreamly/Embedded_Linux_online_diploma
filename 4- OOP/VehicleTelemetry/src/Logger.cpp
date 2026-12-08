
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Logger.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements centralized event buffering, singleton access,
 *     file persistence, and logging failure handling.
 *
 * Responsibilities:
 *     - Maintain a single Logger instance.
 *     - Buffer events using circular FIFO indexing.
 *     - Preserve event ordering during file output.
 *     - Attempt recovery from file access failures.
 *     - Track overwritten and rejected events.
 *     - Report current logging health.
 *
 * Dependencies:
 *     - Logger.hpp
 *     - <ctime>
 *     - <iomanip>
 *     - <sstream>
 *     - <filesystem>
 *     - <system_error>
 *     - <utility>
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file Logger.cpp
 * @brief Implementation of centralized system logging.
 */

#include "Logger.hpp"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <filesystem>
#include <system_error>
#include <utility>

/*============================================================================
 * Internal Formatting Utilities
 *===========================================================================*/

namespace
{

    const char *toString(LogLevel level)
    {
        switch (level)
        {
        case LogLevel::Info:
            return "INFO";

        case LogLevel::Warning:
            return "WARNING";

        case LogLevel::Error:
            return "ERROR";

        case LogLevel::Critical:
            return "CRITICAL";
        }

        return "UNKNOWN";
    }

    const char *toString(LogSource source)
    {
        switch (source)
        {
        case LogSource::Vehicle:
            return "Vehicle";

        case LogSource::Simulation:
            return "Simulation";

        case LogSource::Sensors:
            return "Sensors";

        case LogSource::Diagnostics:
            return "Diagnostics";

        case LogSource::ACC:
            return "ACC";

        case LogSource::Logger:
            return "Logger";
        }

        return "Unknown";
    }

    std::string formatTimestamp(
        const std::chrono::system_clock::time_point &timestamp)
    {
        const std::time_t time =
            std::chrono::system_clock::to_time_t(timestamp);

        // Safe under the application's single-threaded execution model.
        const std::tm *localTime = std::localtime(&time);

        if (localTime == nullptr)
        {
            return "INVALID_TIMESTAMP";
        }

        std::ostringstream formatted;

        formatted << std::put_time(
            localTime,
            "%Y-%m-%d %H:%M:%S");

        return formatted.str();
    }

    std::string sanitizeMessage(
        const std::string &message)
    {
        std::string sanitized = message;

        // Preserve one physical log record per event.
        for (char &character : sanitized)
        {
            if (character == '\n' ||
                character == '\r' ||
                character == '\t')
            {
                character = ' ';
            }
        }

        return sanitized;
    }

} // Anonymous namespace

/*============================================================================
 * Singleton Access
 *===========================================================================*/

Logger &Logger::getInstance()
{
    // Construct the singleton on its first use.
    static Logger instance;

    return instance;
}

/*============================================================================
 * File Initialization
 *===========================================================================*/

bool Logger::initialize(
    const std::string &path)
{
    if (path.empty())
    {
        return false;
    }

    // Do not redirect queued events to a different file.
    if (count > 0 &&
        !filePath.empty() &&
        filePath != path)
    {
        return false;
    }

    if (healthy &&
        logFile.is_open() &&
        logFile.good() &&
        filePath == path)
    {
        return true;
    }

    if (logFile.is_open())
    {
        logFile.close();
    }

    logFile.clear();

    healthy = false;

    filePath = path;

    // Create the parent directory if it does not exist.
    const std::filesystem::path destination{filePath};

    const std::filesystem::path parentDirectory =
        destination.parent_path();

    if (!parentDirectory.empty())
    {
        std::error_code error;

        std::filesystem::create_directories(
            parentDirectory,
            error);

        if (error)
        {
            return false;
        }
    }

    // Append mode preserves previously recorded events.
    logFile.open(
        filePath,
        std::ios::out | std::ios::app);

    healthy =
        logFile.is_open() &&
        logFile.good();

    return healthy;
}

/*============================================================================
 * Event Buffering
 *===========================================================================*/

bool Logger::log(
    const LogEvent &event)
{
    // Reject malformed events before modifying the buffer.
    if (event.message.empty())
    {
        ++droppedEvents;

        return false;
    }

    // Prepare the event before modifying existing buffer state.
    LogEvent pendingEvent = event;

    // Overwrite the oldest pending event if the buffer is full.
    if (count == buffer.size())
    {
        buffer[tail] = std::move(pendingEvent);

        head = (head + 1) % buffer.size();

        tail = (tail + 1) % buffer.size();

        ++droppedEvents;

        return true;
    }

    // Insert the event at the next available buffer position.
    buffer[tail] = std::move(pendingEvent);

    tail = (tail + 1) % buffer.size();

    ++count;

    return true;
}

/*============================================================================
 * Individual Event Persistence
 *===========================================================================*/

bool Logger::writeEvent(
    const LogEvent &event)
{
    if (!logFile.is_open() ||
        !logFile.good())
    {
        healthy = false;

        return false;
    }

    // Format the complete record before writing to the stream.
    std::ostringstream record;

    record
        << "["
        << formatTimestamp(event.timestamp)
        << "] "
        << "[Cycle "
        << event.cycleID
        << "] "
        << "["
        << toString(event.level)
        << "] "
        << "["
        << toString(event.source)
        << "] "
        << sanitizeMessage(event.message)
        << '\n';

    logFile << record.str();

    // Confirm stream-level writing before releasing the event.
    logFile.flush();

    if (!logFile.good())
    {
        healthy = false;

        return false;
    }

    healthy = true;

    return true;
}

/*============================================================================
 * FIFO Buffer Persistence
 *===========================================================================*/

bool Logger::flush()
{
    // No pending events require persistence.
    if (count == 0)
    {
        return true;
    }

    // Attempt to recover the configured output stream.
    if (!healthy ||
        !logFile.is_open() ||
        !logFile.good())
    {
        if (filePath.empty())
        {
            healthy = false;

            return false;
        }

        if (!initialize(filePath))
        {
            return false;
        }
    }

    // Persist pending events in their original FIFO order.
    while (count > 0)
    {
        const LogEvent &event = buffer[head];

        // Preserve the failed event for a later retry.
        if (!writeEvent(event))
        {
            healthy = false;

            if (logFile.is_open())
            {
                logFile.close();
            }

            logFile.clear();

            return false;
        }

        // Release the event only after successful stream output.
        buffer[head].message.clear();

        head = (head + 1) % buffer.size();

        --count;
    }

    return true;
}

/*============================================================================
 * Logging Shutdown
 *===========================================================================*/

bool Logger::close()
{
    // Attempt to persist all remaining events.
    const bool flushed = flush();

    bool closed{true};

    if (logFile.is_open())
    {
        logFile.close();

        closed = !logFile.fail();
    }

    logFile.clear();

    healthy = false;

    // Preserve unwritten events and the configured file path
    // so that an explicit retry remains possible.
    return flushed && closed;
}

/*============================================================================
 * Dropped Event Counter
 *===========================================================================*/

std::uint64_t Logger::getDroppedEvents() const
{
    return droppedEvents;
}

/*============================================================================
 * Logging Status Access
 *===========================================================================*/

LoggerStatus Logger::getStatus() const
{
    return {
        healthy &&
            logFile.is_open() &&
            logFile.good(),

        count,

        droppedEvents};
}

/*============================================================================
 * End of File
 *===========================================================================*/
