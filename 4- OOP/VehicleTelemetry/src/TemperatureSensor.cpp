
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : TemperatureSensor.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements engine temperature sensor initialization
 *     and measurement processing.
 *
 * Responsibilities:
 *     - Initialize temperature sensor identity.
 *     - Bind centralized data references.
 *     - Validate and publish engine temperature measurements.
 *
 * Dependencies:
 *     - TemperatureSensor.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file TemperatureSensor.cpp
 * @brief Implementation of the engine temperature sensor.
 */

#include "TemperatureSensor.hpp"

/*============================================================================
 * Constructor
 *===========================================================================*/

TemperatureSensor::TemperatureSensor(
    const RawReading &input,
    SensorReading &output,
    const MeasurementRange &range)
    : Sensor{3, "TemperatureSensor"},
      input{input},
      output{output},
      range{range}
{
}

/*============================================================================
 * Sensor Processing
 *===========================================================================*/

void TemperatureSensor::process()
{
    Sensor::validateReading(input, output, range);
}
