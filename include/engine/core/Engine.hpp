#pragma once

#include "engine/core/SimState.hpp"

#include <chrono>
#include <cstdint>

namespace cast {

// ─── Engine ───────────────────────────────────────────────────────────────────
//
// Central controller for CASTEngine. Owns the main loop and coordinates
// subsystem lifetime: init → run → shutdown.
//
// Loop design — three distinct rates:
//
//   Wall clock (variable)  ──▶  deltaTime fed into accumulator
//   Simulation (fixed)     ──▶  simulate(FIXED_STEP) called N times per frame
//   Render     (per frame) ──▶  render(alpha) called once per frame after sim drain
//
//   Frame budget: ~16.67 ms  (60 FPS target, paced via sleep_for)
//   Sim step:     ~3.33 ms   (300 Hz) — decoupled from render rate
//
//   The accumulator pattern ensures the simulation always advances in equal
//   increments regardless of how long a frame actually took. This is the
//   foundation of determinism: given the same inputs, the same sequence of
//   simulate() calls will always produce the same state.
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

    // ── Frame pacing ─────────────────────────────────────────────────────────
    static constexpr std::uint32_t TARGET_FPS   = 60;
    static constexpr Seconds       FRAME_BUDGET { 1.0 / TARGET_FPS };

    // ── Simulation timestep ───────────────────────────────────────────────────
    // Decoupled from render rate. 300 Hz gives fine-grained deterministic steps
    // while remaining a clean integer multiple of common render rates
    // (60, 120 Hz). Change this value only deliberately — it affects replay,
    // netcode, and any recorded input that references sim tick count.
    static constexpr double FIXED_STEP = 1.0 / 300.0;

    // ── Exit conditions ───────────────────────────────────────────────────────
    static constexpr std::uint32_t MAX_FRAMES    = 0;    // 0 = unlimited
    static constexpr double        MAX_RUNTIME_S = 3.0;  // seconds; 0 = unlimited

    // ── Per-frame callbacks ───────────────────────────────────────────────────
    void update(double deltaTime);    // high-level logic: IO poll, camera, audio
    void simulate(double fixedStep);  // deterministic sim tick: physics, vehicles
    void render(double alpha);        // alpha = accumulator / FIXED_STEP ∈ [0, 1)

    // ── Timing and loop state ─────────────────────────────────────────────────
    bool          m_running      { false };
    std::uint32_t m_frameCount   { 0 };
    std::uint32_t m_simStepCount { 0 };
    double        m_accumulator  { 0.0 };

    // ── Simulation state (double-buffered) ───────────────────────────────────
    StateBuffer m_state {};
};

} // namespace cast