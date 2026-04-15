#pragma once

#include <variant>
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace cast {

// ─── Messages ─────────────────────────────────────────────────────────────────

struct InputMessage {
    float throttle;
    float brake;
    float steering;
};

struct PhysicsUpdateMessage {
    uint32_t entityId;
    glm::vec3 position;
    glm::quat orientation;
    glm::vec3 velocity;
};

struct RenderStateMessage {
    // Data needed by renderer to draw a frame
};

using Message = std::variant<
    InputMessage,
    PhysicsUpdateMessage,
    RenderStateMessage
>;

// ─── Unit Interface ──────────────────────────────────────────────────────────

class Unit {
public:
    virtual ~Unit() = default;
    
    // Process messages and perform work. 
    // To be called in each unit's own thread or by the kernel.
    virtual void step() = 0;
};

} // namespace cast
