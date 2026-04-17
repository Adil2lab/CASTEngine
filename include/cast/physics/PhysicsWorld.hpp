/**
 * @file PhysicsWorld.hpp
 * @brief High-frequency physics simulation unit.
 */

#pragma once

#include "cast/core/Unit.hpp"

namespace cast {

/**
 * @class PhysicsWorld
 * @brief Manages the 1000Hz physics simulation for the racing engine.
 * 
 * This unit implements advanced vehicle dynamics, including Featherstone's
 * algorithm for suspension articulation and the Pacejka Magic Formula for
 * tire force calculations.
 */
class PhysicsWorld : public Unit {
public:
    /**
     * @brief Constructs the PhysicsWorld and initializes solver parameters.
     */
    PhysicsWorld();

    /**
     * @brief Default destructor.
     */
    ~PhysicsWorld() override = default;

    /**
     * @brief Executes a physics simulation step.
     * 
     * Processes input messages and integrates the simulation state.
     */
    void step() override;

private:
    /**
     * @brief Solves for tire forces using the Pacejka Magic Formula.
     * @param fixedStep The simulation timestep.
     */
    void solveTireForces(float fixedStep);
    
    /**
     * @brief Solves suspension dynamics using Featherstone's Algorithm.
     * @param fixedStep The simulation timestep.
     */
    void solveSuspension(float fixedStep);
};

} // namespace cast
