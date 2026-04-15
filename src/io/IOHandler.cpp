#include "cast/io/IOHandler.hpp"
#include <iostream>

namespace cast {

IOHandler::IOHandler() {
    std::cout << "[IO] Initialising 1000Hz DirectInput sampler...\n";
}

void IOHandler::step() {
    sampleDirectInput();
}

void IOHandler::sampleDirectInput() {
    // 1000Hz HID sampling logic
}

} // namespace cast
