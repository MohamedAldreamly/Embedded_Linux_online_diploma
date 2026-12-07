
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Sensor.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the abstract base class shared by all vehicle
 *     sensor components.
 *
 * Responsibilities:
 *     - Maintain immutable sensor identification.
 *     - Provide a unified sensor processing interface.
 *     - Provide a reusable reading validation mechanism.
 *     - Support polymorphic sensor processing.
 *
 * Dependencies:
 *     - CommonTypes.hpp
 *     - SystemConfig.hpp
 *     - <string_view>
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file Sensor.hpp
 * @brief Abstract base class for vehicle sensor components.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef SENSOR_HPP
#define SENSOR_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "CommonTypes.hpp"
#include "SystemConfig.hpp"

#include <string_view>

/*============================================================================
 * Class Definition
 *===========================================================================*/

/**
 * @class Sensor
 * @brief Abstract base class for all vehicle sensors.
 *
 * @details
 * Provides a common interface for sensor identification,
 * reading validation, and polymorphic processing.
 *
 * Derived sensor classes implement the process() method
 * according to their associated telemetry signals.
 *
 * @note Sensor identity remains unchanged throughout the
 *       lifetime of the object.
 *
 * @note Sensor objects do not own the centralized telemetry data.
 *
 * @see SpeedSensor
 * @see RadarSensor
 * @see TemperatureSensor
 * @see Battery
 * @see FuelSensor
 */
class Sensor
{
private:
    /**
     * @brief Unique identifier of the sensor.
     */
    const SensorID id;

    /**
     * @brief Non-owning view of the sensor name.
     *
     * @note The referenced text must remain valid throughout
     *       the lifetime of the sensor object.
     */
    const std::string_view name;

protected:
    /**
     * @brief Initializes the sensor identity.
     *
     * @param[in] id Unique sensor identifier.
     * @param[in] name Non-owning view of the sensor name.
     *
     * @pre The referenced name must outlive the sensor object.
     *
     * @post Sensor identity is initialized and remains immutable.
     */
    Sensor(SensorID id, std::string_view name);

    /**
     * @brief Validates a raw sensor reading.
     *
     * @details
     * Performs validation in the following order:
     *     1. Reading availability.
     *     2. Numerical validity.
     *     3. Measurement range.
     *
     * Publishes the processed reading and its corresponding
     * validation status.
     *
     * @param[in] input Raw sensor reading.
     * @param[out] output Processed reading and validation status.
     * @param[in] range Permitted measurement range.
     *
     * @pre Range boundaries must be finite and min <= max.
     *
     * @post Output represents the current validation result.
     *
     * @note Measurement range boundaries are inclusive.
     * @note Diagnostic severity classification is not performed here.
     */
    static void validateReading(
        const RawReading &input,
        SensorReading &output,
        const MeasurementRange &range);

public:
    /**
     * @brief Returns the unique sensor identifier.
     *
     * @return Sensor identifier.
     */
    SensorID getID() const;

    /**
     * @brief Returns the sensor name.
     *
     * @return Non-owning view of the sensor name.
     */
    std::string_view getName() const;

    /**
     * @brief Processes the associated raw telemetry readings.
     *
     * @details
     * Implemented by each derived sensor class to validate
     * its associated signals and update the corresponding
     * processed telemetry data.
     *
     * @post Associated processed readings are updated.
     */
    virtual void process() = 0;

    /**
     * @brief Virtual destructor for polymorphic sensor objects.
     */
    virtual ~Sensor() = default;
};

/*============================================================================
 * End of File
 *===========================================================================*/

#endif // SENSOR_HPP
