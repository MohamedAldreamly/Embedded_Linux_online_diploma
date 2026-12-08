
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Logger.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the centralized logging component responsible for
 *     buffering and persisting system execution events.
 *
 * Responsibilities:
 *     - Provide a single shared logging instance.
 *     - Accept structured system log events.
 *     - Maintain a fixed-capacity circular FIFO buffer.
 *     - Write buffered events to a persistent log file.
 *     - Handle file access and writing failures.
 *     - Track dropped and pending log events.
 *     - Publish logging subsystem health information.
 *
 * Dependencies:
 *     - CommonTypes.hpp
 *     - SystemConfig.hpp
 *     - <array>
 *     - <fstream>
 *     - <string>
 *     - <cstddef>
 *     - <cstdint>
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file Logger.hpp
 * @brief Centralized system logging interface.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef LOGGER_HPP
#define LOGGER_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "CommonTypes.hpp"
#include "SystemConfig.hpp"

#include <array>
#include <fstream>
#include <string>
#include <cstddef>
#include <cstdint>

/*============================================================================
 * Class Definition
 *===========================================================================*/

/**
 * @class Logger
 * @brief Centralized singleton logging component.
 *
 * @details
 * Accepts structured system events and temporarily stores
 * them in a fixed-capacity circular FIFO buffer.
 *
 * Buffered events are written to a persistent file in
 * chronological submission order.
 *
 * If the buffer becomes full, the oldest pending event is
 * overwritten and the dropped-event counter is incremented.
 *
 * File failures do not automatically discard pending events.
 *
 * @note Designed for single-threaded execution.
 * @note The buffer has a fixed number of event slots.
 * @note Event messages may use dynamic memory.
 * @note Logging failures must not stop the control subsystem.
 *
 * @see LogEvent
 * @see LoggerStatus
 */
class Logger
{
private:
    /*========================================================================
     * File Management
     *=======================================================================*/

    /// Output file stream used for persistent logging.
    std::ofstream logFile;

    /// Configured log file path retained for reopening attempts.
    std::string filePath{};

    /*========================================================================
     * Circular FIFO Buffer
     *=======================================================================*/

    /// Fixed-capacity storage for pending log events.
    std::array<
        LogEvent,
        Config::LOG_BUFFER_CAPACITY>
        buffer{};

    /// Index of the oldest pending event.
    std::size_t head{0};

    /// Index of the next event insertion position.
    std::size_t tail{0};

    /// Current number of pending events.
    std::size_t count{0};

    /*========================================================================
     * Logging Health Information
     *=======================================================================*/

    /// Total number of rejected or overwritten events.
    std::uint64_t droppedEvents{0};

    /// Indicates whether the log file is currently usable.
    bool healthy{false};

    /*========================================================================
     * Singleton Lifecycle
     *=======================================================================*/

    /**
     * @brief Constructs the single logging instance.
     */
    Logger() = default;

    /**
     * @brief Destroys the logging instance.
     *
     * @note Explicit close() is required for pending-event handling.
     */
    ~Logger() = default;

    /*========================================================================
     * Internal File Operations
     *=======================================================================*/

    /**
     * @brief Writes one log event to the configured output file.
     *
     * @param[in] event Event to be written.
     *
     * @return true if stream writing and flushing succeed.
     * @return false otherwise.
     *
     * @pre The log file must be open and usable.
     *
     * @note Does not remove events from the circular buffer.
     */
    bool writeEvent(
        const LogEvent &event);

public:
    /*========================================================================
     * Singleton Access
     *=======================================================================*/

    /**
     * @brief Returns the single shared logging instance.
     *
     * @return Reference to the application-wide Logger object.
     */
    static Logger &getInstance();

    /*========================================================================
     * Deleted Copy and Move Operations
     *=======================================================================*/

    Logger(const Logger &) = delete;

    Logger &operator=(const Logger &) = delete;

    Logger(Logger &&) = delete;

    Logger &operator=(Logger &&) = delete;

    /*========================================================================
     * Public Logging Interface
     *=======================================================================*/

    /**
     * @brief Initializes or reopens the logging output file.
     *
     * @param[in] path Destination log file path.
     *
     * @return true if the file is successfully opened.
     * @return false otherwise.
     *
     * @note Pending events and counters are preserved.
     * @note Existing file contents are preserved using append mode.
     * @note Cannot switch destinations while events are pending.
     */
    bool initialize(
        const std::string &path);

    /**
     * @brief Adds a structured event to the circular buffer.
     *
     * @param[in] event Event to be buffered.
     *
     * @return true if the submitted event is accepted.
     * @return false if the event is rejected.
     *
     * @post The event is queued if accepted.
     *
     * @note If the buffer is full, the oldest event is overwritten.
     * @note Acceptance does not imply successful file persistence.
     */
    bool log(
        const LogEvent &event);

    /**
     * @brief Attempts to write all pending events in FIFO order.
     *
     * @return true if all pending events are written.
     * @return false if writing cannot be completed.
     *
     * @note Failed events remain pending for future attempts.
     * @note May attempt to reopen the configured file.
     */
    bool flush();

    /**
     * @brief Attempts to flush pending events and close the log file.
     *
     * @return true if pending events are flushed and closure succeeds.
     * @return false otherwise.
     *
     * @note Unwritten events remain in memory for explicit retry.
     */
    bool close();

    /**
     * @brief Returns the cumulative number of dropped events.
     *
     * @return Number of rejected or overwritten log events.
     */
    std::uint64_t getDroppedEvents() const;

    /**
     * @brief Returns the current logging subsystem status.
     *
     * @return Snapshot containing health and event counters.
     */
    LoggerStatus getStatus() const;
};

/*============================================================================
 * Compile-Time Configuration Validation
 *===========================================================================*/

static_assert(
    Config::LOG_BUFFER_CAPACITY > 0,
    "Logger buffer capacity must be greater than zero.");

#endif // LOGGER_HPP
