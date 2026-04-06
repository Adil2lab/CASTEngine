#pragma once

#include <chrono>
#include <cstdint>

namespace cast {

// ─── Engine ───────────────────────────────────────────────────────────────────
//
// Central controller for CASTEngine. Owns the main loop and coordinates
// subsystem lifetime: init → run → shutdown.
//
// Loop design:
//   - Variable timestep for now; a fixed-timestep accumulator will be layered
//     on top once the physics subsystem is introduced.
//   - update() and render() are intentionally separate — this boundary will
//     matter when render runs at a different rate than the simulation tick.
//
// Exit conditions (temporary, for development):
//   - MAX_FRAMES:    hard frame cap  (0 = disabled)
//   - MAX_RUNTIME_S: wall-clock cap in seconds (0.0 = disabled)
// ─────────────────────────────────────────────────────────────────────────────

class Engine {
public:
    Engine()                         = default;
    ~Engine()                        = default;

    Engine(const Engine&)            = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&)                 = delete;
    Engine& operator=(Engine&&)      = delete;

    // Initialise all registered subsystems.
    // Returns false if any subsystem fails to start.
    bool init();

    // Enter the main loop. Blocks until shutdown is requested.
    void run();

    // Tear down all subsystems in reverse-init order.
    void shutdown();

private:
    using Clock     = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;
    using Seconds   = std::chrono::duration<double>;

    // ── Exit conditions ───────────────────────────────────────────────────────
    static constexpr std::uint32_t MAX_FRAMES    = 0;    // 0 = unlimited
    static constexpr double        MAX_RUNTIME_S = 3.0;  // seconds; 0 = unlimited

    // ── Per-frame callbacks ───────────────────────────────────────────────────
    void update(double deltaTime);
    void render();

    // ── State ─────────────────────────────────────────────────────────────────
    bool          m_running    { false };
    std::uint32_t m_frameCount { 0 };
};

} // namespace cast