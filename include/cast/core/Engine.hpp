#pragma once

#include "cast/core/ECS.hpp"
#include "cast/core/SPSCQueue.hpp"
#include "cast/core/Unit.hpp"

#include <chrono>
#include <vector>
#include <memory>
#include <thread>
#include <atomic>

namespace cast {

/**
 * @brief Stackless microkernel for the simulation engine.
 * Coordinates inter-unit communication via SPSC queues.
 */
class Engine {
public:
    Engine();
    ~Engine();

    bool init();
    void run();
    void shutdown();

    // Kernel/Message Bus API
    void sendMessage(Unit* target, const Message& msg);

private:
    using Clock     = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;
    using Seconds   = std::chrono::duration<double>;

    // ── Simulation Timestep ─────────────────────────────────────────────────
    // 1000Hz as requested for professional-grade F1 simulation
    static constexpr double FIXED_STEP = 1.0 / 1000.0;

    void updateKernel();
    void simulate(double dt);
    void render(double alpha);

    std::atomic<bool> m_running{false};
    
    // ECS State
    CarStateTable m_ecs;

    // Sub-units
    std::unique_ptr<Unit> m_physics;
    std::unique_ptr<Unit> m_renderer;
    std::unique_ptr<Unit> m_io;
    std::unique_ptr<Unit> m_audio;

    // SPSC Queues for inter-unit communication
    // Each unit has an incoming queue. (Kernel-to-Unit)
    std::unique_ptr<SPSCQueue<Message>> m_physicsQueue;
    std::unique_ptr<SPSCQueue<Message>> m_rendererQueue;
    std::unique_ptr<SPSCQueue<Message>> m_ioQueue;
    std::unique_ptr<SPSCQueue<Message>> m_audioQueue;
};

} // namespace cast
