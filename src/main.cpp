#include "engine/core/Engine.hpp"

#include <cstdlib>
#include <iostream>

int main()
{
    std::cout << "==============================\n"
              << "  CASTEngine  |  v0.1.0\n"
              << "  Racing Simulation Engine\n"
              << "==============================\n\n";

    cast::Engine engine;

    if (!engine.init()) {
        std::cerr << "[FATAL] Engine initialisation failed. Aborting.\n";
        return EXIT_FAILURE;
    }

    engine.run();
    engine.shutdown();

    return EXIT_SUCCESS;
}