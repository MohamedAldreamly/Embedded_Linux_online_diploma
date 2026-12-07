
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : SpeedSensor.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the vehicle speed sensor component responsible for
 *     validating raw speed measurements.
 *
 * Responsibilities:
 *     - Maintain the speed sensor identity.
 *     - Access raw vehicle speed measurements.
 *     - Validate measurements against configured limits.
 *     - Update processed vehicle speed data.
 *
 * Dependencies:
 *     - Sensor.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file SpeedSensor.hpp
 * @brief Vehicle speed sensor interface.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef SPEED_SENSOR_HPP
#define SPEED_SENSOR_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "Sensor.hpp"

/*============================================================================
 * Class Definition
 *===========================================================================*/

/**
 * @class SpeedSensor
 * @brief Processes and validates vehicle speed measurements.
 *
 * @details
 * Inherits the common sensor interface and validation mechanism
 * from the Sensor base class.
 *
 * Reads raw vehicle speed measurements and publishes processed
 * readings using the configured measurement range.
 *
 * @note Speed measurements are expressed in km/h.
 * @note The sensor does not own its input, output, or configuration.
 * @note Diagnostic severity classification is performed by Diagnostics.
 *
 * @see Sensor
 * @see RawReading
 * @see SensorReading
 * @see MeasurementRange
 */
class SpeedSensor : public Sensor
{
private:
    /**
     * @brief Non-owning reference to the raw speed measurement.
     */
    const RawReading &input;

    /**
     * @brief Non-owning reference to the processed speed measurement.
     */
    SensorReading &output;

    /**
     * @brief Non-owning reference to the permitted speed range.
     */
    const MeasurementRange &range;

public:
    /**
     * @brief Constructs the vehicle speed sensor.
     *
     * @param[in] input Raw speed measurement.
     * @param[out] output Processed speed measurement.
     * @param[in] range Permitted speed measurement range.
     *
     * @pre All referenced objects must outlive the sensor.
     * @pre Measurement range boundaries must be valid.
     *
     * @post Sensor identity and data references are initialized.
     *
     * @note The assigned sensor ID is 1.
     * @note The assigned sensor name is "SpeedSensor".
     */
    SpeedSensor(
        const RawReading &input,
        SensorReading &output,
        const MeasurementRange &range);

    /**
     * @brief Processes the current raw speed measurement.
     *
     * @details
     * Uses the common validation mechanism provided by Sensor
     * to check availability, numerical validity, and range.
     *
     * @post The processed speed measurement contains the current
     *       value and corresponding validation status.
     *
     * @note This method does not perform diagnostic classification
     *       or generate corrective control commands.
     */
    void process() override;
};

/*============================================================================
 * End of File
 *===========================================================================*/

#endif // SPEED_SENSOR_HPP
