/**
 * @file Unit.hpp
 * @brief Base interface for engine units and message definitions.
 */

#pragma once

#include <variant>
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace cast {

// ─── Messages ─────────────────────────────────────────────────────────────────

/**
 * @struct InputMessage
 * @brief Message containing user input data.
 */
struct InputMessage {
    float throttle; /**< Throttle position (0.0 to 1.0). */
    float brake;    /**< Brake position (0.0 to 1.0). */
    float steering; /**< Steering angle (-1.0 to 1.0). */
};

/**
 * @struct PhysicsUpdateMessage
 * @brief Message containing physics state updates for an entity.
 */
struct PhysicsUpdateMessage {
    uint32_t entityId;      /**< ID of the entity being updated. */
    glm::vec3 position;     /**< New world-space position. */
    glm::quat orientation;  /**< New world-space orientation. */
    glm::vec3 velocity;     /**< New linear velocity. */
};

/**
 * @struct RenderStateMessage
 * @brief Message containing data required for rendering a frame.
 */
struct RenderStateMessage {
    // Data needed by renderer to draw a frame
};

/**
 * @typedef Message
 * @brief Variant type representing any message that can be sent between units.
 */
using Message = std::variant<
    InputMessage,
    PhysicsUpdateMessage,
    RenderStateMessage
>;

// ─── Unit Interface ──────────────────────────────────────────────────────────

/**
 * @class Unit
 * @brief Abstract base class for all engine subsystems (units).
 * 
 * Each unit runs a specific part of the simulation (e.g., Physics, Graphics)
 * and communicates with other units via messages.
 */
class Unit {
public:
    /**
     * @brief Virtual destructor for proper cleanup of derived units.
     */
    virtual ~Unit() = default;
    
    /**
     * @brief Performs a single execution step for the unit.
     * 
     * This method is called by the kernel to allow the unit to process 
     * messages and perform its specific work.
     */
    virtual void step() = 0;
};

} // namespace cast
