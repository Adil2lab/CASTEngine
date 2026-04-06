#include "engine/core/Engine.hpp"

#include <iomanip>
#include <iostream>

namespace cast {

// ─────────────────────────────────────────────────────────────────────────────

bool Engine::init()
{
    std::cout << "[Engine] Initialising CASTEngine v0.1.0\n";

    // Subsystems will be initialised here in dependency order:
    //   io → audio → physics → graphics
    // Nothing to wire up yet — the call sites are already in the right places.

    m_running    = true;
    m_frameCount = 0;

    std::cout << "[Engine] Init complete.\n";
    return true;
}

// ─────────────────────────────────────────────────────────────────────────────

void Engine::run()
{
    std::cout << "[Engine] Entering main loop.\n\n";

    const TimePoint startTime = Clock::now();
    TimePoint       lastTime  = startTime;

    while (m_running) {

        // ── Delta time ───────────────────────────────────────────────────────
        const TimePoint now       = Clock::now();
        const double    deltaTime = Seconds{ now - lastTime }.count();
        const double    runtime   = Seconds{ now - startTime }.count();
        lastTime = now;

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

        // ── Frame ────────────────────────────────────────────────────────────
        update(deltaTime);
        render();

        ++m_frameCount;

        // ── Debug timing output (once per second) ────────────────────────────
        // Uses a simple floor comparison to avoid a persistent accumulator.
        const auto prevSecond = static_cast<std::uint32_t>(runtime - deltaTime);
        const auto currSecond = static_cast<std::uint32_t>(runtime);

        if (currSecond > prevSecond) {
            std::cout << std::fixed << std::setprecision(4)
                      << "[Engine] t=" << std::setw(6) << runtime   << "s"
                      << "  dt="       << std::setw(9) << deltaTime << "s"
                      << "  frame="    << m_frameCount
                      << '\n';
        }
    }

    const double totalRuntime = Seconds{ Clock::now() - startTime }.count();
    std::cout << "\n[Engine] Loop exited. "
              << m_frameCount << " frames in "
              << std::fixed << std::setprecision(3) << totalRuntime << "s"
              << " (avg "
              << std::setprecision(2)
              << (static_cast<double>(m_frameCount) / totalRuntime)
              << " fps)\n";
}

// ─────────────────────────────────────────────────────────────────────────────

void Engine::update(double deltaTime)
{
    // Simulation tick. Subsystems will be driven from here:
    //   io.poll() → physics.step(deltaTime) → audio.update()
    //
    // deltaTime is in seconds. Physics will consume a fixed timestep
    // via an accumulator once that subsystem is introduced.
    (void)deltaTime;
}

void Engine::render()
{
    // Render submission. The graphics subsystem will be driven from here.
    // Intentionally separate from update() — render may run at a
    // different frequency (e.g. uncapped or vsync'd) vs the sim tick.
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