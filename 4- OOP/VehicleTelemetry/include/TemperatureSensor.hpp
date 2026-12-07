
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : TemperatureSensor.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the engine temperature sensor responsible for
 *     validating raw engine temperature measurements.
 *
 * Responsibilities:
 *     - Maintain temperature sensor identity.
 *     - Access raw engine temperature measurements.
 *     - Validate measurements against configured limits.
 *     - Update processed engine temperature data.
 *
 * Dependencies:
 *     - Sensor.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file TemperatureSensor.hpp
 * @brief Engine temperature sensor interface.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef TEMPERATURE_SENSOR_HPP
#define TEMPERATURE_SENSOR_HPP

#include "Sensor.hpp"

/**
 * @class TemperatureSensor
 * @brief Processes and validates engine temperature measurements.
 *
 * @details
 * Uses the common Sensor validation mechanism to validate
 * raw engine temperature readings.
 *
 * @note Temperature is expressed in degrees Celsius.
 * @note The sensor does not own its referenced data.
 * @see Sensor
 */
class TemperatureSensor : public Sensor
{
private:
    /// Non-owning reference to the raw engine temperature.
    const RawReading &input;

    /// Non-owning reference to the processed engine temperature.
    SensorReading &output;

    /// Non-owning reference to the permitted temperature range.
    const MeasurementRange &range;

public:
    /**
     * @brief Constructs the engine temperature sensor.
     *
     * @param[in] input Raw engine temperature measurement.
     * @param[out] output Processed engine temperature measurement.
     * @param[in] range Permitted temperature range.
     *
     * @pre All referenced objects must outlive the sensor.
     * @pre Range boundaries must be valid.
     *
     * @post Sensor identity and references are initialized.
     *
     * @note The assigned sensor ID is 3.
     */
    TemperatureSensor(
        const RawReading &input,
        SensorReading &output,
        const MeasurementRange &range);

    /**
     * @brief Processes the current engine temperature measurement.
     *
     * @details
     * Validates availability, numerical validity, and range.
     *
     * @post The processed engine temperature reading is updated.
     *
     * @note Overheating classification is performed by Diagnostics.
     */
    void process() override;
};

#endif // TEMPERATURE_SENSOR_HPP
