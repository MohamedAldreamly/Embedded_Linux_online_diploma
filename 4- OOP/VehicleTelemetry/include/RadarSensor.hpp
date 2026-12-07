
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : RadarSensor.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the radar sensor responsible for validating
 *     raw obstacle distance measurements.
 *
 * Responsibilities:
 *     - Maintain radar sensor identity.
 *     - Access raw obstacle distance measurements.
 *     - Validate measurements against configured limits.
 *     - Update processed radar distance data.
 *
 * Dependencies:
 *     - Sensor.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file RadarSensor.hpp
 * @brief Radar distance sensor interface.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef RADAR_SENSOR_HPP
#define RADAR_SENSOR_HPP

#include "Sensor.hpp"

/**
 * @class RadarSensor
 * @brief Processes and validates obstacle distance measurements.
 *
 * @details
 * Reuses the common validation mechanism provided by Sensor
 * to process raw radar distance readings.
 *
 * @note Distance measurements are expressed in meters.
 * @note The sensor does not own its referenced data.
 * @see Sensor
 */
class RadarSensor : public Sensor
{
private:
    /// Non-owning reference to the raw radar distance.
    const RawReading &input;

    /// Non-owning reference to the processed radar distance.
    SensorReading &output;

    /// Non-owning reference to the permitted distance range.
    const MeasurementRange &range;

public:
    /**
     * @brief Constructs the radar sensor.
     *
     * @param[in] input Raw radar distance measurement.
     * @param[out] output Processed radar distance measurement.
     * @param[in] range Permitted distance range.
     *
     * @pre All referenced objects must outlive the sensor.
     * @pre Range boundaries must be valid.
     *
     * @post Sensor identity and references are initialized.
     *
     * @note The assigned sensor ID is 2.
     */
    RadarSensor(
        const RawReading &input,
        SensorReading &output,
        const MeasurementRange &range);

    /**
     * @brief Processes the current radar distance measurement.
     *
     * @details
     * Validates availability, numerical validity, and range.
     *
     * @post The processed radar reading is updated.
     *
     * @note Diagnostic classification is not performed here.
     */
    void process() override;
};

#endif // RADAR_SENSOR_HPP
