
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Sensor.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements common sensor identification and reading
 *     validation functionality.
 *
 * Responsibilities:
 *     - Initialize immutable sensor identity.
 *     - Provide access to sensor identification.
 *     - Validate raw telemetry readings.
 *
 * Dependencies:
 *     - Sensor.hpp
 *     - <cmath>
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file Sensor.cpp
 * @brief Implementation of the common sensor functionality.
 */

#include "Sensor.hpp"

#include <cmath>

/*============================================================================
 * Constructor
 *===========================================================================*/

Sensor::Sensor(SensorID id, std::string_view name)
    : id{id},
      name{name}
{
}

/*============================================================================
 * Sensor Identification
 *===========================================================================*/

SensorID Sensor::getID() const
{
    return id;
}

std::string_view Sensor::getName() const
{
    return name;
}

/*============================================================================
 * Reading Validation
 *===========================================================================*/

void Sensor::validateReading(
    const RawReading &input,
    SensorReading &output,
    const MeasurementRange &range)
{
    // Step 1: Check reading availability.
    if (!input.available)
    {
        output.value = 0.0;
        output.status = ReadingStatus::Unavailable;
        return;
    }

    // Step 2: Reject non-finite values (NaN and infinity).
    if (!std::isfinite(input.value))
    {
        output.value = 0.0;
        output.status = ReadingStatus::Invalid;
        return;
    }

    // Step 3: Validate the inclusive measurement range.
    if (input.value < range.min || input.value > range.max)
    {
        output.value = 0.0;
        output.status = ReadingStatus::Invalid;
        return;
    }

    // Step 4: Publish the validated reading.
    output.value = input.value;
    output.status = ReadingStatus::Valid;
}

/*============================================================================
 * End of File
 *===========================================================================*/
