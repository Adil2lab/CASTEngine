/**
 * @file Engine.cpp
 * @brief Implementation of the Engine microkernel and main loop.
 */

#include "cast/core/Engine.hpp"
#include "cast/physics/PhysicsWorld.hpp"
#include "cast/renderer/VulkanRenderer.hpp"
#include "cast/io/IOHandler.hpp"
#include "cast/audio/AudioSystem.hpp"

#include <iostream>
#include <thread>

namespace cast {

Engine::Engine() 
    : m_physicsQueue(std::make_unique<SPSCQueue<Message>>(1024))
    , m_rendererQueue(std::make_unique<SPSCQueue<Message>>(1024))
    , m_ioQueue(std::make_unique<SPSCQueue<Message>>(1024))
    , m_audioQueue(std::make_unique<SPSCQueue<Message>>(1024))
{
    // Initialize queues with sufficient capacity for high-frequency updates.
}

Engine::~Engine() {
    shutdown();
}

bool Engine::init() {
    std::cout << "[Kernel] Bootstrapping CASTEngine Microkernel...\n";

    // Initialize units as unique pointers to manage their lifetimes automatically.
    m_physics  = std::make_unique<PhysicsWorld>();
    m_renderer = std::make_unique<VulkanRenderer>();
    m_io       = std::make_unique<IOHandler>();
    m_audio    = std::make_unique<AudioSystem>();

    // Initialise ECS for a single car.
    m_ecs.resize(1); // One F1 car

    m_running = true;
    return true;
}

void Engine::run() {
    std::cout << "[Kernel] Simulating at 1000Hz.\n";

    TimePoint lastTime = Clock::now();
    double accumulator = 0.0;

    // Main Engine Loop
    while (m_running) {
        TimePoint currentTime = Clock::now();
        double frameTime = Seconds{currentTime - lastTime}.count();
        lastTime = currentTime;

        // Cap frame time to prevent "spiral of death" during heavy loads.
        if (frameTime > 0.25) frameTime = 0.25;

        accumulator += frameTime;

        // Step 1: Message Bus update
        // Poll units and route messages.
        updateKernel();

        // Step 2: 1000Hz Simulation loop
        // Ensure fixed-step physics integration for determinism.
        while (accumulator >= FIXED_STEP) {
            simulate(FIXED_STEP);
            accumulator -= FIXED_STEP;
        }

        // Step 3: Variable rate rendering
        // Use the remaining accumulator time (alpha) for interpolation.
        render(accumulator / FIXED_STEP);

        // Relax for CPU if needed - but with 1000Hz target we stay tight.
        // On Intel HD 620, we don't want to over-consume power while maintaining latency.
        std::this_thread::yield();
    }
}

void Engine::updateKernel() {
    // Poll units for outgoing messages and route them to incoming queues.
    // In a fully stackless design, units push messages to a central queue
    // which the kernel then distributes.
    
    // For now, units just process their own incoming messages.
    m_io->step();
    m_physics->step();
    m_renderer->step();
    m_audio->step();
}

void Engine::simulate(double dt) {
    // Drive physics and car dynamics logic.
    // Featherstone's suspension and Pacejka tire forces go here.
}

void Engine::render(double alpha) {
    // Dynamic rendering via Vulkan 1.4
    // alpha can be used to interpolate positions between physics steps.
}

void Engine::shutdown() {
    if (!m_running) return;
    std::cout << "[Kernel] Initiating shutdown sequence.\n";
    m_running = false;
}

} // namespace cast
