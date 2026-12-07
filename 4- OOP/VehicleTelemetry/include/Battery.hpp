
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : Battery.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the battery monitoring component responsible for
 *     validating battery charge and temperature measurements.
 *
 * Responsibilities:
 *     - Maintain battery sensor identity.
 *     - Access raw battery charge and temperature measurements.
 *     - Independently validate both telemetry signals.
 *     - Update processed battery telemetry data.
 *
 * Dependencies:
 *     - Sensor.hpp
 *
 * Design Reference:
 *     Software Architecture and Design Description (SADD V1.0)
 *
 ******************************************************************************/

/**
 * @file Battery.hpp
 * @brief Battery charge and temperature sensor interface.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef BATTERY_HPP
#define BATTERY_HPP

#include "Sensor.hpp"

/**
 * @class Battery
 * @brief Processes battery charge and temperature measurements.
 *
 * @details
 * Represents a single sensor component that produces two independent
 * telemetry signals: battery charge and battery temperature.
 *
 * Each signal is validated separately using its corresponding
 * measurement range.
 *
 * @note Battery charge is expressed as a percentage.
 * @note Battery temperature is expressed in degrees Celsius.
 * @note Both signals share the same sensor identifier.
 * @note The component does not own its referenced data.
 *
 * @see Sensor
 */
class Battery : public Sensor
{
private:
    /*========================================================================
     * Raw Telemetry References
     *=======================================================================*/

    /// Non-owning reference to the raw battery charge.
    const RawReading &chargeInput;

    /// Non-owning reference to the raw battery temperature.
    const RawReading &temperatureInput;

    /*========================================================================
     * Processed Telemetry References
     *=======================================================================*/

    /// Non-owning reference to the processed battery charge.
    SensorReading &chargeOutput;

    /// Non-owning reference to the processed battery temperature.
    SensorReading &temperatureOutput;

    /*========================================================================
     * Measurement Configuration References
     *=======================================================================*/

    /// Non-owning reference to the permitted battery charge range.
    const MeasurementRange &chargeRange;

    /// Non-owning reference to the permitted battery temperature range.
    const MeasurementRange &temperatureRange;

public:
    /**
     * @brief Constructs the battery monitoring component.
     *
     * @param[in] chargeInput Raw battery charge measurement.
     * @param[in] temperatureInput Raw battery temperature measurement.
     * @param[out] chargeOutput Processed battery charge measurement.
     * @param[out] temperatureOutput Processed battery temperature.
     * @param[in] chargeRange Permitted battery charge range.
     * @param[in] temperatureRange Permitted battery temperature range.
     *
     * @pre All referenced objects must outlive the battery component.
     * @pre Both measurement ranges must be valid.
     * @pre The two output references must identify distinct readings.
     *
     * @post Battery identity and all data references are initialized.
     *
     * @note The assigned sensor ID is 4.
     * @note The assigned sensor name is "Battery".
     */
    Battery(
        const RawReading &chargeInput,
        const RawReading &temperatureInput,
        SensorReading &chargeOutput,
        SensorReading &temperatureOutput,
        const MeasurementRange &chargeRange,
        const MeasurementRange &temperatureRange);

    /**
     * @brief Processes battery charge and temperature readings.
     *
     * @details
     * Independently validates both battery telemetry signals
     * using the common Sensor validation mechanism.
     *
     * A failure in one signal does not prevent the other signal
     * from being validated and published.
     *
     * @post Both processed battery readings are updated.
     *
     * @note Diagnostic classification is performed separately
     *       by the Diagnostics component.
     */
    void process() override;
};

#endif // BATTERY_HPP
