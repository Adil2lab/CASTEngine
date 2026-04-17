/**
 * @file ECS.hpp
 * @brief Data-Oriented Entity Component System for car states.
 */

#pragma once

#include <vector>
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace cast {

/**
 * @struct CarStateTable
 * @brief Data-Oriented ECS structure for Car State.
 * 
 * This structure follows the Structure of Arrays (SoA) pattern, which is
 * optimized for cache hits during high-frequency simulation steps.
 * Each attribute of the car is stored in a separate linear vector.
 */
struct CarStateTable {
    // Kinematics
    /** @brief 3D position of each car. */
    std::vector<glm::vec3> position;
    /** @brief Linear velocity of each car. */
    std::vector<glm::vec3> velocity;
    /** @brief Orientation of each car as a quaternion. */
    std::vector<glm::quat> orientation;
    /** @brief Angular velocity of each car. */
    std::vector<glm::vec3> angularVelocity;

    // Simulation Data
    /** @brief Temperature of the Front-Left tire in Celsius. */
    std::vector<float>     tireTempFL;
    /** @brief Temperature of the Front-Right tire in Celsius. */
    std::vector<float>     tireTempFR;
    /** @brief Temperature of the Rear-Left tire in Celsius. */
    std::vector<float>     tireTempRL;
    /** @brief Temperature of the Rear-Right tire in Celsius. */
    std::vector<float>     tireTempRR;
    /** @brief Current fuel amount in kilograms. */
    std::vector<float>     fuelAmount;

    /**
     * @brief Resizes all component vectors to accommodate n cars.
     * @param n The new number of cars.
     */
    void resize(size_t n) {
        position.resize(n);
        velocity.resize(n);
        orientation.resize(n);
        angularVelocity.resize(n);
        tireTempFL.resize(n);
        tireTempFR.resize(n);
        tireTempRL.resize(n);
        tireTempRR.resize(n);
        fuelAmount.resize(n);
    }

    /**
     * @brief Returns the number of car entities in the table.
     * @return Number of cars.
     */
    size_t size() const {
        return position.size();
    }
};

} // namespace cast
