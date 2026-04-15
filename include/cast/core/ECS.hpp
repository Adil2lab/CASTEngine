#pragma once

#include <vector>
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace cast {

/**
 * @brief Data-Oriented ECS structure for Car State.
 * Optimized for cache hits with linear arrays (SoA).
 */
struct CarStateTable {
    // Kinematics
    std::vector<glm::vec3> position;
    std::vector<glm::vec3> velocity;
    std::vector<glm::quat> orientation;
    std::vector<glm::vec3> angularVelocity;

    // Simulation Data
    std::vector<float>     tireTempFL; // Front-Left
    std::vector<float>     tireTempFR; // Front-Right
    std::vector<float>     tireTempRL; // Rear-Left
    std::vector<float>     tireTempRR; // Rear-Right
    std::vector<float>     fuelAmount;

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

    size_t size() const {
        return position.size();
    }
};

} // namespace cast
