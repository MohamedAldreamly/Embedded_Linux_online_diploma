
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : SpeedSensor.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements vehicle speed sensor initialization and
 *     measurement processing.
 *
 * Responsibilities:
 *     - Initialize the sensor identity.
 *     - Establish references to centralized system data.
 *     - Validate and publish processed speed measurements.
 *
 * Dependencies:
 *     - SpeedSensor.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file SpeedSensor.cpp
 * @brief Implementation of the vehicle speed sensor.
 */

#include "SpeedSensor.hpp"

/*============================================================================
 * Constructor
 *===========================================================================*/

SpeedSensor::SpeedSensor(
    const RawReading &input,
    SensorReading &output,
    const MeasurementRange &range)
    : Sensor{1, "SpeedSensor"},
      input{input},
      output{output},
      range{range}
{
}

/*============================================================================
 * Sensor Processing
 *===========================================================================*/

void SpeedSensor::process()
{
    // Reuse the common validation mechanism provided by Sensor.
    Sensor::validateReading(input, output, range);
}

/*============================================================================
 * End of File
 *===========================================================================*/
