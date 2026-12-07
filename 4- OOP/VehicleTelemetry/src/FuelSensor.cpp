
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : FuelSensor.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Implements fuel level sensor initialization and processing.
 *
 * Responsibilities:
 *     - Initialize fuel sensor identity.
 *     - Bind centralized data references.
 *     - Validate and publish fuel level measurements.
 *
 * Dependencies:
 *     - FuelSensor.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file FuelSensor.cpp
 * @brief Implementation of the fuel level sensor.
 */

#include "FuelSensor.hpp"

/*============================================================================
 * Constructor
 *===========================================================================*/

FuelSensor::FuelSensor(
    const RawReading &input,
    SensorReading &output,
    const MeasurementRange &range)
    : Sensor{5, "FuelSensor"},
      input{input},
      output{output},
      range{range}
{
}

/*============================================================================
 * Sensor Processing
 *===========================================================================*/

void FuelSensor::process()
{
    Sensor::validateReading(input, output, range);
}
