/**
 * @file main.cpp
 * @brief Entry point for the CASTEngine application.
 */

#include "cast/core/Engine.hpp"
#include <cstdlib>
#include <iostream>

/**
 * @brief Main function to initialize and run the CASTEngine.
 * @return EXIT_SUCCESS on clean exit, EXIT_FAILURE otherwise.
 */
int main()
{
    std::cout << "==============================\n"
              << "  CASTEngine  |  v0.1.0\n"
              << "  Racing Simulation Engine\n"
              << "==============================\n\n";

    cast::Engine engine;

    // Initialize the microkernel and all sub-units.
    if (!engine.init()) {
        std::cerr << "[FATAL] Engine initialisation failed. Aborting.\n";
        return EXIT_FAILURE;
    }

    // Enter the high-frequency simulation and rendering loop.
    engine.run();

    // Clean up resources before exit.
    engine.shutdown();

    return EXIT_SUCCESS;
}
