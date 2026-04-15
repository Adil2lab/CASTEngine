#pragma once

#include "cast/core/Unit.hpp"

namespace cast {

class AudioSystem : public Unit {
public:
    AudioSystem();
    ~AudioSystem() override = default;

    void step() override;
};

} // namespace cast
