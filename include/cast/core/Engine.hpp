/**
 * @file Engine.hpp
 * @brief Main engine controller for the CASTEngine.
 * @author CASTEngine Team
 * @date 2024
 */

#pragma once

#include "cast/core/ECS.hpp"
#include "cast/core/SPSCQueue.hpp"
#include "cast/core/Unit.hpp"

#include <chrono>
#include <vector>
#include <memory>
#include <thread>
#include <atomic>

/**
 * @namespace cast
 * @brief Root namespace for the Computational Automotive Simulation Toolkit.
 */
namespace cast {

/**
 * @class Engine
 * @brief Stackless microkernel for the simulation engine.
 * 
 * The Engine class acts as the central orchestrator, managing the lifecycle
 * of various simulation units (Physics, Graphics, Audio, IO) and coordinating
 * their communication via lock-free SPSC queues. It implements a decoupled
 * main loop with a fixed-step simulation and variable-rate rendering.
 */
class Engine {
public:
    /**
     * @brief Constructs the Engine and initializes communication queues.
     */
    Engine();

    /**
     * @brief Destructor ensures a clean shutdown of all engine components.
     */
    ~Engine();

    /**
     * @brief Initializes the engine's microkernel and all sub-units.
     * @return true if initialization was successful, false otherwise.
     */
    bool init();

    /**
     * @brief Starts the main engine loop.
     * 
     * This method runs until m_running is set to false. It handles the
     * timing logic for the fixed-step simulation (1000Hz) and variable
     * rate rendering.
     */
    void run();

    /**
     * @brief Signals the engine to stop its main loop and shut down.
     */
    void shutdown();

    /**
     * @brief Sends a message to a specific target unit.
     * @param target Pointer to the destination unit.
     * @param msg The message to be delivered.
     */
    void sendMessage(Unit* target, const Message& msg);

private:
    using Clock     = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;
    using Seconds   = std::chrono::duration<double>;

    /**
     * @brief Fixed simulation timestep (1.0 / 1000.0) for high-fidelity physics.
     */
    static constexpr double FIXED_STEP = 1.0 / 1000.0;

    /**
     * @brief Updates the kernel by polling units and routing messages.
     */
    void updateKernel();

    /**
     * @brief Performs a single simulation step.
     * @param dt The delta time for this step.
     */
    void simulate(double dt);

    /**
     * @brief Renders the current state of the engine.
     * @param alpha Interpolation factor for smooth rendering between simulation steps.
     */
    void render(double alpha);

    /**
     * @brief Atomic flag indicating if the engine loop is running.
     */
    std::atomic<bool> m_running{false};
    
    /**
     * @brief The Entity Component System state table containing all car data.
     */
    CarStateTable m_ecs;

    /** @brief Physics subsystem unit. */
    std::unique_ptr<Unit> m_physics;
    /** @brief Renderer subsystem unit. */
    std::unique_ptr<Unit> m_renderer;
    /** @brief Input/Output handler unit. */
    std::unique_ptr<Unit> m_io;
    /** @brief Audio system unit. */
    std::unique_ptr<Unit> m_audio;

    /** @brief Incoming queue for the physics unit. */
    std::unique_ptr<SPSCQueue<Message>> m_physicsQueue;
    /** @brief Incoming queue for the renderer unit. */
    std::unique_ptr<SPSCQueue<Message>> m_rendererQueue;
    /** @brief Incoming queue for the I/O unit. */
    std::unique_ptr<SPSCQueue<Message>> m_ioQueue;
    /** @brief Incoming queue for the audio unit. */
    std::unique_ptr<SPSCQueue<Message>> m_audioQueue;
};

} // namespace cast
