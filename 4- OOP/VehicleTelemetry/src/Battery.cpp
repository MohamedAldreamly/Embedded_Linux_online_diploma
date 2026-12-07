
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Battery.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements battery component initialization and independent
 *     charge and temperature measurement validation.
 *
 * Responsibilities:
 *     - Initialize battery sensor identity.
 *     - Bind battery telemetry and configuration references.
 *     - Independently validate charge and temperature measurements.
 *     - Publish both processed battery readings.
 *
 * Dependencies:
 *     - Battery.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file Battery.cpp
 * @brief Implementation of the battery monitoring component.
 */

#include "Battery.hpp"

/*============================================================================
 * Constructor
 *===========================================================================*/

Battery::Battery(
    const RawReading &chargeInput,
    const RawReading &temperatureInput,
    SensorReading &chargeOutput,
    SensorReading &temperatureOutput,
    const MeasurementRange &chargeRange,
    const MeasurementRange &temperatureRange)
    : Sensor{4, "Battery"},
      chargeInput{chargeInput},
      temperatureInput{temperatureInput},
      chargeOutput{chargeOutput},
      temperatureOutput{temperatureOutput},
      chargeRange{chargeRange},
      temperatureRange{temperatureRange}
{
}

/*============================================================================
 * Battery Processing
 *===========================================================================*/

void Battery::process()
{
    // Validate battery charge independently.
    Sensor::validateReading(
        chargeInput,
        chargeOutput,
        chargeRange);

    // Validate battery temperature independently.
    Sensor::validateReading(
        temperatureInput,
        temperatureOutput,
        temperatureRange);
}
