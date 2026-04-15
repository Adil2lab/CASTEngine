#pragma once

#include "cast/core/Unit.hpp"

namespace cast {

class PhysicsWorld : public Unit {
public:
    PhysicsWorld();
    ~PhysicsWorld() override = default;

    void step() override;

private:
    // Pacejka Magic Formula Solver
    void solveTireForces(float fixedStep);
    
    // Featherstone's Algorithm for suspension
    void solveSuspension(float fixedStep);
};

} // namespace cast
