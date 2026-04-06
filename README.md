# CASTEngine

**Computational Automotive Simulation Toolkit**

---

## 🚀 Overview

CASTEngine is a high-performance, cross-platform racing simulation engine written in C++, designed with a **95% simulation and 5% arcade** philosophy.

It focuses on delivering **deterministic, high-frequency physics** while maintaining **stable real-time performance (60+ FPS)**, even on limited hardware.

The engine is being developed as both:

* A game engine for motorsport titles
* A professional-grade simulation platform

---

## 🧠 Core Philosophy

* **Simulation First** — Realistic physics is the foundation
* **Performance Driven** — Optimization from day one
* **Modular Design** — Clean separation of systems
* **Deterministic Systems** — Same input, same output
* **Scalable Architecture** — From simple prototypes to advanced sims

---

## 🏗️ Architecture

CASTEngine follows a **microkernel-based architecture** with modular subsystems:

```
[ Engine Kernel ]
       ↓
---------------------------------
| Physics | Graphics | Audio | IO |
---------------------------------
       ↓
[ Platform Abstraction Layer ]
       ↓
[ OS / Hardware ]
```

### Key Design Choices:

* Microkernel core for system control
* Data-Oriented Design (DOD) for performance-critical systems
* Hybrid communication (direct calls + event system)
* Cross-platform abstraction layer

---

## ⚙️ Core Systems

### 🧠 Physics Unit

* High-frequency simulation (300–1000 Hz)
* Deterministic and cache-friendly
* Vehicle dynamics, tire models, aerodynamics

### 🎮 Graphics Unit

* Real-time rendering pipeline
* Optimized for performance and scalability
* Future support for advanced rendering techniques

### 🔊 Audio Unit

* Event-driven sound system
* Engine, tire, and environmental audio

### 🎛️ Input/Output Unit

* Support for keyboard, controller, and steering wheels
* Force Feedback (FFB) system
* Low-latency input handling

---

## 📊 Planned Features

* Advanced telemetry system (real-time + export)
* Deterministic replay system (input-based)
* Plugin system for custom modules
* Motorsport frameworks (F1, GT, etc.)
* AI-assisted tuning and driver systems
* Full cross-platform support (Linux → Windows → others)

---

## ⚡ Performance Goals

* Stable **60+ FPS rendering**
* Physics simulation under **1 ms per step**
* Minimal input latency
* Efficient memory usage (cache-friendly design)

---

## 🛠️ Tech Stack

* Language: **C++ (modern standard)**
* Build System: **CMake**
* Platform: **Linux (primary), cross-platform planned**
* Rendering: OpenGL (initial), Vulkan (future)

---

## 🎯 Project Goals

CASTEngine aims to become a **lightweight yet powerful alternative** to traditional racing simulation engines by focusing on:

* Efficiency over excess
* Precision over approximation
* Control over abstraction

---

## 📌 Status

🚧 Early Development — Core architecture and engine foundation in progress.

---

## 🤝 Contribution

Currently a solo project. Contributions and collaboration may be opened in the future.

---

## 📜 License

To be decided.

---

## 💡 Vision

> Build a simulation engine that is not only realistic, but also efficient enough to run anywhere — without compromise.
