
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : ScenarioData.hpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines deterministic telemetry datasets used by the
 *     simulation engine.
 *
 * Responsibilities:
 *     - Define normal baseline telemetry values.
 *     - Construct complete raw telemetry samples.
 *     - Store predefined simulation scenarios.
 *     - Verify scenario capacities at compile time.
 *
 * Dependencies:
 *     - CommonTypes.hpp
 *     - SystemConfig.hpp
 *     - <array>
 *     - <cstddef>
 *
 * Design Reference:
 *     SADD V1.0 with revised ACC protection policy V1.2.
 *
 ******************************************************************************/

/**
 * @file ScenarioData.hpp
 * @brief Predefined deterministic simulation datasets.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

#ifndef SCENARIO_DATA_HPP
#define SCENARIO_DATA_HPP

/*============================================================================
 * Includes
 *===========================================================================*/

#include "CommonTypes.hpp"
#include "SystemConfig.hpp"

#include <array>
#include <cstddef>

/*============================================================================
 * Scenario Data Namespace
 *===========================================================================*/

namespace ScenarioData
{

    /*============================================================================
     * Baseline Telemetry Values
     *===========================================================================*/

    inline constexpr double NORMAL_SPEED{80.0};
    inline constexpr double NORMAL_RADAR_DISTANCE{80.0};
    inline constexpr double NORMAL_ENGINE_TEMP{85.0};
    inline constexpr double NORMAL_BATTERY_CHARGE{85.0};
    inline constexpr double NORMAL_BATTERY_TEMP{30.0};
    inline constexpr double NORMAL_FUEL_LEVEL{70.0};

    /*============================================================================
     * Sample Construction
     *===========================================================================*/

    /**
     * @brief Constructs a complete raw telemetry sample.
     *
     * @param[in] speed Vehicle speed in km/h.
     * @param[in] radar Obstacle distance in meters.
     * @param[in] engineTemp Engine temperature in Celsius.
     * @param[in] batteryCharge Battery charge percentage.
     * @param[in] batteryTemp Battery temperature in Celsius.
     * @param[in] fuel Remaining fuel percentage.
     *
     * @return Complete raw telemetry sample.
     *
     * @note All generated readings are marked as available.
     * @note Default arguments represent normal operating conditions.
     * @note Measurements are intentionally not validated here.
     */
    inline constexpr RawTelemetryData makeSample(
        double speed = NORMAL_SPEED,
        double radar = NORMAL_RADAR_DISTANCE,
        double engineTemp = NORMAL_ENGINE_TEMP,
        double batteryCharge = NORMAL_BATTERY_CHARGE,
        double batteryTemp = NORMAL_BATTERY_TEMP,
        double fuel = NORMAL_FUEL_LEVEL)
    {
        return {
            {speed, true},
            {radar, true},
            {engineTemp, true},
            {batteryCharge, true},
            {batteryTemp, true},
            {fuel, true}};
    }

    /*============================================================================
     * Scenario 1: Speed Reduction
     *
     * Objective:
     *     Verify temperature-related speed reduction, target achievement,
     *     command reactivation, and automatic protection release.
     *===========================================================================*/

    inline constexpr std::array<RawTelemetryData, 13>
        SPEED_REDUCTION{{//         Speed  Radar  Engine
                         makeSample(80.0, 80.0, 85.0),
                         makeSample(90.0, 80.0, 90.0),
                         makeSample(100.0, 80.0, 98.0),
                         makeSample(110.0, 80.0, 105.0),
                         makeSample(120.0, 80.0, 110.0),
                         makeSample(110.0, 80.0, 112.0),
                         makeSample(100.0, 80.0, 110.0),
                         makeSample(90.0, 80.0, 108.0),
                         makeSample(115.0, 80.0, 108.0),
                         makeSample(100.0, 80.0, 106.0),
                         makeSample(100.0, 80.0, 100.0),
                         makeSample(95.0, 80.0, 94.0),
                         makeSample(90.0, 80.0, 90.0)}};

    /*============================================================================
     * Scenario 2: Speed Limitation
     *
     * Objective:
     *     Verify excessive-speed classification, speed limitation,
     *     dynamic de-escalation, and automatic protection release.
     *===========================================================================*/

    inline constexpr std::array<RawTelemetryData, 13>
        SPEED_LIMITATION{{makeSample(80.0),
                          makeSample(100.0),
                          makeSample(120.0),
                          makeSample(121.0),
                          makeSample(149.0),
                          makeSample(150.0),
                          makeSample(180.0),
                          makeSample(140.0),
                          makeSample(110.0),
                          makeSample(100.0),
                          makeSample(115.0),
                          makeSample(100.0),
                          makeSample(90.0)}};

    /*============================================================================
     * Scenario 3: Controlled Stop
     *
     * Objective:
     *     Verify critical engine overheating, controlled stopping,
     *     and automatic protection de-escalation without requiring
     *     the simulated vehicle to reach zero speed.
     *===========================================================================*/

    inline constexpr std::array<RawTelemetryData, 12>
        CONTROLLED_STOP{{//         Speed  Radar  Engine
                         makeSample(80.0, 80.0, 85.0),
                         makeSample(90.0, 80.0, 98.0),
                         makeSample(110.0, 80.0, 108.0),
                         makeSample(120.0, 80.0, 114.0),
                         makeSample(120.0, 80.0, 115.0),
                         makeSample(80.0, 80.0, 125.0),
                         makeSample(40.0, 80.0, 130.0),
                         makeSample(40.0, 80.0, 110.0),
                         makeSample(60.0, 80.0, 108.0),
                         makeSample(80.0, 80.0, 100.0),
                         makeSample(80.0, 80.0, 90.0),
                         makeSample(90.0, 80.0, 85.0)}};

    /*============================================================================
     * Scenario 4: Emergency Braking
     *
     * Objective:
     *     Verify radar-related corrective actions, emergency braking,
     *     target achievement, and latched emergency protection.
     *===========================================================================*/

    inline constexpr std::array<RawTelemetryData, 12>
        EMERGENCY_BRAKING{{//         Speed  Radar
                           makeSample(100.0, 80.0),
                           makeSample(110.0, 60.0),
                           makeSample(110.0, 50.0),
                           makeSample(110.0, 31.0),
                           makeSample(110.0, 30.0),
                           makeSample(105.0, 15.0),
                           makeSample(100.0, 11.0),
                           makeSample(100.0, 10.0),
                           makeSample(60.0, 5.0),
                           makeSample(0.0, 5.0),
                           makeSample(0.0, 35.0),
                           makeSample(0.0, 80.0)}};

    /*============================================================================
     * Scenario 5: Multiple Faults
     *
     * Objective:
     *     Verify simultaneous diagnostic faults, priority arbitration,
     *     protection escalation, and invalid telemetry handling.
     *===========================================================================*/

    inline constexpr std::array<RawTelemetryData, 14>
        MULTIPLE_FAULTS{{// Speed, Radar, Engine, Charge, Battery Temp, Fuel

                         makeSample(80.0, 80.0, 85.0, 85.0, 30.0, 70.0),
                         makeSample(100.0, 60.0, 96.0, 50.0, 35.0, 25.0),
                         makeSample(110.0, 50.0, 106.0, 30.0, 40.0, 20.0),
                         makeSample(130.0, 40.0, 110.0, 20.0, 45.0, 10.0),
                         makeSample(150.0, 35.0, 110.0, 15.0, 50.0, 5.0),
                         makeSample(140.0, 25.0, 112.0, 10.0, 55.0, 4.0),
                         makeSample(130.0, 20.0, 115.0, 8.0, 55.0, 4.0),
                         makeSample(100.0, 15.0, 110.0, 5.0, 60.0, 3.0),
                         makeSample(80.0, 10.0, 108.0, 5.0, 65.0, 3.0),
                         makeSample(40.0, 5.0, 100.0, 4.0, 60.0, 3.0),
                         makeSample(0.0, 20.0, 95.0, 4.0, 55.0, 3.0),
                         makeSample(0.0, 80.0, 90.0, 20.0, 45.0, 3.0),

                         // Intentionally invalid radar measurement.
                         makeSample(0.0, 160.0, 90.0, 20.0, 45.0, 3.0),

                         makeSample(0.0, 80.0, 85.0, 85.0, 30.0, 70.0)}};

    /*============================================================================
     * Compile-Time Dataset Verification
     *===========================================================================*/

    inline constexpr std::size_t TOTAL_SCENARIOS{5};

    inline constexpr std::size_t TOTAL_SAMPLES{
        SPEED_REDUCTION.size() +
        SPEED_LIMITATION.size() +
        CONTROLLED_STOP.size() +
        EMERGENCY_BRAKING.size() +
        MULTIPLE_FAULTS.size()};

    static_assert(
        TOTAL_SCENARIOS == Config::MAX_SCENARIOS,
        "Unexpected number of simulation scenarios.");

    static_assert(
        !SPEED_REDUCTION.empty() &&
            SPEED_REDUCTION.size() <= Config::MAX_SCENARIO_SAMPLES,
        "Invalid speed reduction scenario size.");

    static_assert(
        !SPEED_LIMITATION.empty() &&
            SPEED_LIMITATION.size() <= Config::MAX_SCENARIO_SAMPLES,
        "Invalid speed limitation scenario size.");

    static_assert(
        !CONTROLLED_STOP.empty() &&
            CONTROLLED_STOP.size() <= Config::MAX_SCENARIO_SAMPLES,
        "Invalid controlled stop scenario size.");

    static_assert(
        !EMERGENCY_BRAKING.empty() &&
            EMERGENCY_BRAKING.size() <= Config::MAX_SCENARIO_SAMPLES,
        "Invalid emergency braking scenario size.");

    static_assert(
        !MULTIPLE_FAULTS.empty() &&
            MULTIPLE_FAULTS.size() <= Config::MAX_SCENARIO_SAMPLES,
        "Invalid multiple faults scenario size.");

    static_assert(
        TOTAL_SAMPLES == 64,
        "Unexpected total simulation sample count.");

} // namespace ScenarioData

/*============================================================================
 * End of File
 *===========================================================================*/

#endif // SCENARIO_DATA_HPP
