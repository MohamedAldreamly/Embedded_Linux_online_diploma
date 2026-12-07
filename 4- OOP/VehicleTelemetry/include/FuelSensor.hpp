
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : FuelSensor.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the fuel level sensor responsible for validating
 *     raw fuel level measurements.
 *
 * Responsibilities:
 *     - Maintain fuel sensor identity.
 *     - Access raw fuel level measurements.
 *     - Validate measurements against configured limits.
 *     - Update processed fuel level data.
 *
 * Dependencies:
 *     - Sensor.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file FuelSensor.hpp
 * @brief Fuel level sensor interface.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef FUEL_SENSOR_HPP
#define FUEL_SENSOR_HPP

#include "Sensor.hpp"

/**
 * @class FuelSensor
 * @brief Processes and validates fuel level measurements.
 *
 * @details
 * Uses the common Sensor validation mechanism to validate
 * raw fuel level readings.
 *
 * @note Fuel level is expressed as a percentage.
 * @note The sensor does not own its referenced data.
 * @see Sensor
 */
class FuelSensor : public Sensor
{
private:
    /// Non-owning reference to the raw fuel level.
    const RawReading &input;

    /// Non-owning reference to the processed fuel level.
    SensorReading &output;

    /// Non-owning reference to the permitted fuel level range.
    const MeasurementRange &range;

public:
    /**
     * @brief Constructs the fuel level sensor.
     *
     * @param[in] input Raw fuel level measurement.
     * @param[out] output Processed fuel level measurement.
     * @param[in] range Permitted fuel level range.
     *
     * @pre All referenced objects must outlive the sensor.
     * @pre Range boundaries must be valid.
     *
     * @post Sensor identity and references are initialized.
     *
     * @note The assigned sensor ID is 5.
     */
    FuelSensor(
        const RawReading &input,
        SensorReading &output,
        const MeasurementRange &range);

    /**
     * @brief Processes the current fuel level measurement.
     *
     * @details
     * Validates availability, numerical validity, and range.
     *
     * @post The processed fuel level reading is updated.
     *
     * @note Low-fuel classification is performed by Diagnostics.
     */
    void process() override;
};

#endif // FUEL_SENSOR_HPP
