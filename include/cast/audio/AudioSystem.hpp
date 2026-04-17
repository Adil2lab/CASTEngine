/**
 * @file AudioSystem.hpp
 * @brief Spatial audio and engine sound synthesis unit.
 */

#pragma once

#include "cast/core/Unit.hpp"

namespace cast {

/**
 * @class AudioSystem
 * @brief Manages spatialized audio and real-time engine sound synthesis.
 */
class AudioSystem : public Unit {
public:
    /**
     * @brief Constructs the audio system and initializes the audio backend.
     */
    AudioSystem();

    /**
     * @brief Default destructor.
     */
    ~AudioSystem() override = default;

    /**
     * @brief Executes an audio processing step.
     */
    void step() override;
};

} // namespace cast
