# GEMINI.md

## 🚀 Project Overview
**CASTEngine (Computational Automotive Simulation Toolkit)** is a high-performance, cross-platform racing simulation engine written in **C++20**. It is designed with a **"Simulation First"** philosophy (95% simulation / 5% arcade), focusing on deterministic, high-frequency physics (300–1000 Hz) while maintaining stable real-time rendering performance.

### Core Architecture
- **Microkernel Core:** The `Engine` class (in `src/core`) acts as the central controller, managing the lifetime and execution of modular subsystems.
- **Decoupled Main Loop:** 
  - **Simulation:** Fixed-step (`FIXED_STEP = 1.0 / 1000.0`) for physics and vehicle dynamics.
  - **Rendering:** Variable-rate (`TARGET_FPS = 60`) with sub-step interpolation (`alpha`).
- **Subsystems:** Currently defined as stubs in `include/engine/`:
  - `Physics`: Rigid bodies, tire models, collision detection.
  - `Graphics`: Rendering pipeline (Vulkan/OpenGL).
  - `Audio`: Spatialization and mixing.
  - `IO`: Input polling (FFB, controllers) and streaming.

---

## 🛠️ Building and Running

### Prerequisites
- **C++20** compatible compiler (GCC 10+, Clang 10+).
- **CMake 3.22+**.
- **Internet Connection:** Required for first-time builds to fetch dependencies (GLM) via `FetchContent`.

### Build Commands
```bash
cmake --build build
```

### Running the Engine
```bash
./bin/CASTEngine
```

---

## 📐 Development Conventions

### Coding Standards
- **Namespace:** All core logic resides within the `cast` namespace.
- **Naming Conventions:**
  - `PascalCase` for classes and types (e.g., `Engine`, `PhysicsWorld`).
  - `camelCase` for methods and variables (e.g., `init()`, `deltaTime`).
  - `m_` prefix for private member variables (e.g., `m_running`).
  - `SCREAMING_SNAKE_CASE` for constants (e.g., `FIXED_STEP`).
- **Memory Management:** Prefer stack allocation or smart pointers (`std::unique_ptr`, `std::shared_ptr`). Avoid raw `new`/`delete`.
- **Performance:** Prioritize cache-friendly Data-Oriented Design (DOD) for physics-critical systems. And do not use any virtual functions.
- **Documentation:** Every file, class, and method must be thoroughly documented using Doxygen-style comments. Explain the "why" and "how" of the implementation, especially for performance-critical logic.

### Math Library
- **GLM (OpenGL Mathematics):** Used for all 3D transformations, vectors, and quaternions.
- **Usage:** Include via `#include <glm/glm.hpp>`.

---

## 📋 Status & Roadmap
- [x] Core Engine Loop & Accumulator
- [x] CMake Build System with Dependency Management
- [ ] Physics Subsystem Implementation (Rigid Body Dynamics)
- [ ] Graphics Subsystem Integration (Initial Renderer)
- [ ] Input Handling System
