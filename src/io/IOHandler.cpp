/**
 * @file IOHandler.cpp
 * @brief Implementation of high-frequency input sampling.
 */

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
    /**
     * @section InputSampling
     * Use DirectInput or raw HID calls to bypass Windows OS latency.
     * Ensure the polling rate matches the 1000Hz physics loop.
     */
}

} // namespace cast
