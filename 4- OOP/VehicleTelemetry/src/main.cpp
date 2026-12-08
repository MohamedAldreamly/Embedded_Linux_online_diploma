
/******************************************************************************
 * Project      : Vehicle Telemetry and Diagnostic System Simulation
 * File         : main.cpp
 * Author       : Mohamed Aldreamly
 * Created      : 2026-12-07
 * Version      : 1.0.0
 * Language     : C++17
 *
 * Description:
 *     Defines the application entry point responsible for
 *     initializing, executing, and shutting down the complete
 *     vehicle telemetry simulation system.
 *
 * Responsibilities:
 *     - Construct the central Vehicle coordinator.
 *     - Initialize the application.
 *     - Start the simulation execution.
 *     - Perform orderly system shutdown.
 *     - Handle unexpected application exceptions.
 *     - Return the appropriate process exit status.
 *
 * Dependencies:
 *     - Vehicle.hpp
 *     - <iostream>
 *     - <cstdlib>
 *     - <exception>
 *
 * Design Reference:
 *     SADD V1.0 with revised ACC protection policy V1.2.
 *
 ******************************************************************************/

/**
 * @file main.cpp
 * @brief Application entry point.
 * @author Mohamed Aldreamly
 * @date 2026-12-07
 * @version 1.0.0
 */

/*============================================================================
 * Includes
 *===========================================================================*/

#include "Vehicle.hpp"

#include <iostream>
#include <cstdlib>
#include <exception>

/*============================================================================
 * Application Entry Point
 *===========================================================================*/

/**
 * @brief Executes the vehicle telemetry simulation application.
 *
 * @details
 * Constructs the system coordinator and manages the application
 * initialization, execution, and shutdown lifecycle.
 *
 * @return EXIT_SUCCESS if the simulation completes successfully.
 * @return EXIT_FAILURE if initialization or execution fails.
 */
int main()
{
    try
    {
        // Construct the complete system coordinator.
        Vehicle vehicle;

        // Initialize all required system resources.
        if (!vehicle.initialize())
        {
            std::cerr
                << "[APPLICATION] Initialization failed.\n";

            return EXIT_FAILURE;
        }

        // Execute the complete deterministic simulation.
        vehicle.run();

        // Perform orderly shutdown and logging cleanup.
        vehicle.shutdown();

        // Verify the final system execution status.
        if (vehicle.getStatus() != SystemStatus::Completed)
        {
            std::cerr
                << "[APPLICATION] Simulation did not "
                << "complete successfully.\n";

            return EXIT_FAILURE;
        }

        std::cout
            << "\n[APPLICATION] Simulation completed "
            << "successfully.\n";

        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        std::cerr
            << "[APPLICATION] Fatal error: "
            << error.what()
            << '\n';

        return EXIT_FAILURE;
    }
    catch (...)
    {
        std::cerr
            << "[APPLICATION] Unknown fatal error.\n";

        return EXIT_FAILURE;
    }
}

/*============================================================================
 * End of File
 *===========================================================================*/
