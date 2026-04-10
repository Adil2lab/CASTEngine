#include "engine/core/Engine.hpp"

#include <iomanip>
#include <iostream>
#include <thread>

namespace cast {

// ─────────────────────────────────────────────────────────────────────────────

bool Engine::init()
{
    std::cout << "[Engine] Initialising CASTEngine v0.1.0\n";

    // Subsystems will be initialised here in dependency order:
    //   io → audio → physics → graphics
    // Nothing to wire up yet — the call sites are already in the right places.

    m_running      = true;
    m_frameCount   = 0;
    m_simStepCount = 0;
    m_accumulator  = 0.0;

    std::cout << "[Engine] Init complete.\n";
    return true;
}

// ─────────────────────────────────────────────────────────────────────────────

void Engine::run()
{
    std::cout << "[Engine] Entering main loop.\n"
              << "         Render target : " << TARGET_FPS << " FPS"
              << " (" << std::fixed << std::setprecision(2)
              << FRAME_BUDGET.count() * 1000.0 << " ms/frame)\n"
              << "         Sim step      : " << std::setprecision(4)
              << FIXED_STEP * 1000.0 << " ms"
              << " (" << static_cast<int>(1.0 / FIXED_STEP) << " Hz)\n\n";

    const TimePoint startTime = Clock::now();
    TimePoint       lastTime  = startTime;

    while (m_running) {

        const TimePoint frameStart = Clock::now();

        // ── Delta time ───────────────────────────────────────────────────────
        const double deltaTime = Seconds{ frameStart - lastTime }.count();
        const double runtime   = Seconds{ frameStart - startTime }.count();
        lastTime = frameStart;

        // ── Exit conditions ──────────────────────────────────────────────────
        if (MAX_RUNTIME_S > 0.0 && runtime >= MAX_RUNTIME_S) {
            std::cout << "\n[Engine] Runtime limit reached ("
                      << MAX_RUNTIME_S << "s). Stopping.\n";
            m_running = false;
            break;
        }

        if (MAX_FRAMES > 0 && m_frameCount >= MAX_FRAMES) {
            std::cout << "\n[Engine] Frame limit reached ("
                      << MAX_FRAMES << "). Stopping.\n";
            m_running = false;
            break;
        }

        // ── High-level update (variable rate) ────────────────────────────────
        // IO polling, camera, audio — anything that is fine with variable dt.
        update(deltaTime);

        // ── Fixed-step simulation accumulator ────────────────────────────────
        // Snapshot current → previous once, before this frame's sim drain.
        // simulate() will mutate m_state.current; the renderer interpolates
        // between the two slots using alpha = remainder / FIXED_STEP.
        m_state.commit();
        m_accumulator += deltaTime;

        while (m_accumulator >= FIXED_STEP) {
            simulate(FIXED_STEP);
            m_accumulator -= FIXED_STEP;
            ++m_simStepCount;
        }

        // ── Render (variable rate, once per frame) ───────────────────────────
        // alpha ∈ [0.0, 1.0) — how far we are into the current sim step.
        // 0.0 = exactly on previous committed state.
        // 1.0 = exactly on current state (never reached; accumulator < FIXED_STEP).
        const double alpha = m_accumulator / FIXED_STEP;
        render(alpha);

        ++m_frameCount;

        // ── Frame pacing ─────────────────────────────────────────────────────
        const Seconds frameElapsed { Clock::now() - frameStart };
        const Seconds remaining    { FRAME_BUDGET - frameElapsed };

        if (remaining > Seconds{ 0.0 }) {
            std::this_thread::sleep_for(remaining);
        }

        // ── Debug timing output (once per second) ────────────────────────────
        const auto prevSecond = static_cast<std::uint32_t>(runtime - deltaTime);
        const auto currSecond = static_cast<std::uint32_t>(runtime);

        if (currSecond > prevSecond) {
            std::cout << std::fixed << std::setprecision(4)
                      << "[Engine] t="       << std::setw(6)  << runtime              << "s"
                      << "  dt="             << std::setw(9)  << deltaTime            << "s"
                      << "  frame="          << std::setw(5)  << m_frameCount
                      << "  sim_steps="      << std::setw(7)  << m_simStepCount
                      << "  pos.x="          << std::setw(9)  << m_state.current.position.x << "m"
                      << "  alpha="          << std::setprecision(3) << alpha
                      << '\n';
        }
    }

    const double totalRuntime = Seconds{ Clock::now() - startTime }.count();
    std::cout << "\n[Engine] Loop exited."
              << "\n         Render frames : " << m_frameCount
              << "\n         Sim steps     : " << m_simStepCount
              << "\n         Wall time     : "
              << std::fixed << std::setprecision(3) << totalRuntime << "s"
              << "\n         Avg FPS       : "
              << std::setprecision(1)
              << (static_cast<double>(m_frameCount) / totalRuntime) << '\n';
}

// ─────────────────────────────────────────────────────────────────────────────

void Engine::update(double deltaTime)
{
    // High-level, variable-rate logic.
    // Runs once per rendered frame with real elapsed time.
    //   io.poll() → camera.update(deltaTime) → audio.update(deltaTime)
    //
    // Does NOT drive physics or vehicle state — that belongs in simulate().
    (void)deltaTime;
}

void Engine::simulate(double fixedStep)
{
    // Deterministic fixed-rate simulation tick.
    // Always called with the same fixedStep value — this is the guarantee
    // that makes replay, rollback, and lockstep netcode possible.
    //
    // Placeholder: move the body along +X at 10 m/s so interpolation
    // produces a visible, verifiable result. Replace with physics integration.
    //   physics.step(fixedStep) → vehicle.integrate(fixedStep) → collision.solve()
    m_state.current.velocity  = { 10.0f, 0.0f, 0.0f };
    m_state.current.position.x += m_state.current.velocity.x
                                  * static_cast<float>(fixedStep);
}

void Engine::render(double alpha)
{
    // Render submission. The graphics subsystem will be driven from here.
    // interpolate() blends previous and current by alpha for smooth visuals
    // even when the sim tick rate differs from the render rate.
    const SimState view = interpolate(
        m_state.previous,
        m_state.current,
        static_cast<float>(alpha)
    );

    // Temporary: print the interpolated position once per second.
    // This will be replaced by actual draw calls.
    (void)view;
}

// ─────────────────────────────────────────────────────────────────────────────

void Engine::shutdown()
{
    std::cout << "[Engine] Shutting down.\n";

    // Subsystems torn down in reverse-init order:
    //   graphics → audio → physics → io

    std::cout << "[Engine] Shutdown complete.\n";
}

} // namespace cast