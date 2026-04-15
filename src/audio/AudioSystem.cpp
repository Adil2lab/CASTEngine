#include "cast/audio/AudioSystem.hpp"
#include <iostream>

namespace cast {

AudioSystem::AudioSystem() {
    std::cout << "[Audio] Starting spatial audio engine...\n";
}

void AudioSystem::step() {
    // Audio synthesis and spatialization
}

} // namespace cast
