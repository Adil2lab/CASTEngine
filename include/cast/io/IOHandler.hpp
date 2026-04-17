/**
 * @file IOHandler.hpp
 * @brief 1000Hz Input/Output handling unit.
 */

#pragma once

#include "cast/core/Unit.hpp"

namespace cast {

/**
 * @class IOHandler
 * @brief Manages high-frequency input sampling and OS latency bypass.
 * 
 * Samples inputs at 1000Hz to match the physics simulation frequency,
 * ensuring the lowest possible input lag for the driver.
 */
class IOHandler : public Unit {
public:
    /**
     * @brief Constructs the IOHandler and initializes input devices.
     */
    IOHandler();

    /**
     * @brief Default destructor.
     */
    ~IOHandler() override = default;

    /**
     * @brief Executes an I/O sampling step.
     */
    void step() override;

private:
    /**
     * @brief Samples input devices (e.g., DirectInput, HID) at 1000Hz.
     */
    void sampleDirectInput();
};

} // namespace cast
