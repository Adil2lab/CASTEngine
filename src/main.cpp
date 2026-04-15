#include "cast/core/Engine.hpp"
#include <iostream>

int main() {
    cast::Engine engine;

    if (!engine.init()) {
        std::cerr << "Engine initialisation failed!\n";
        return 1;
    }

    engine.run();
    engine.shutdown();

    return 0;
}
