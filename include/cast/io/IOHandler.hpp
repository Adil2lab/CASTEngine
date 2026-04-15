#pragma once

#include "cast/core/Unit.hpp"

namespace cast {

class IOHandler : public Unit {
public:
    IOHandler();
    ~IOHandler() override = default;

    void step() override;

private:
    void sampleDirectInput(); // 1000Hz input sampling
};

} // namespace cast
