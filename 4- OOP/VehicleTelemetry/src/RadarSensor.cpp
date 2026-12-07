
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : RadarSensor.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements radar sensor initialization and processing.
 *
 * Responsibilities:
 *     - Initialize radar sensor identity.
 *     - Bind centralized data references.
 *     - Validate and publish radar distance measurements.
 *
 * Dependencies:
 *     - RadarSensor.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file RadarSensor.cpp
 * @brief Implementation of the radar distance sensor.
 */

#include "RadarSensor.hpp"

/*============================================================================
 * Constructor
 *===========================================================================*/

RadarSensor::RadarSensor(
    const RawReading &input,
    SensorReading &output,
    const MeasurementRange &range)
    : Sensor{2, "RadarSensor"},
      input{input},
      output{output},
      range{range}
{
}

/*============================================================================
 * Sensor Processing
 *===========================================================================*/

void RadarSensor::process()
{
    Sensor::validateReading(input, output, range);
}
