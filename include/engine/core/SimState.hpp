#pragma once

#include <cmath>

namespace cast {

// ─── Vec3 ─────────────────────────────────────────────────────────────────────
//
// Plain 3-component float vector. No methods — operations are free functions.
// Layout is identical to GPU float3, making it safe to memcpy into a UBO later.
// ─────────────────────────────────────────────────────────────────────────────

struct Vec3 {
    float x{ 0.0f };
    float y{ 0.0f };
    float z{ 0.0f };
};

[[nodiscard]] inline Vec3 lerp(const Vec3& a, const Vec3& b, float t) noexcept
{
    return {
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t
    };
}


// ─── Quaternion ───────────────────────────────────────────────────────────────
//
// Unit quaternion representing orientation. Stored as (w, x, y, z).
// Identity = { 1, 0, 0, 0 } — no rotation.
//
// slerp() handles the "short path" automatically via dot-product sign flip.
// It degrades gracefully to lerp+normalise when the two orientations are nearly
// identical (dot > 0.9995), avoiding a divide-by-zero in sinf.
// ─────────────────────────────────────────────────────────────────────────────

struct Quaternion {
    float w{ 1.0f };
    float x{ 0.0f };
    float y{ 0.0f };
    float z{ 0.0f };
};

[[nodiscard]] inline Quaternion slerp(Quaternion a, const Quaternion& b, float t) noexcept
{
    // Cosine of the half-angle between the two orientations.
    float dot = a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;

    // Take the short path: if dot is negative, flip one quaternion.
    // Both q and -q represent the same orientation; we want the arc < 180°.
    const Quaternion bSigned = (dot < 0.0f)
        ? Quaternion{ -b.w, -b.x, -b.y, -b.z }
        : b;
    if (dot < 0.0f) { dot = -dot; }

    // When the orientations are nearly the same, sinf(theta) ≈ 0 and we'd
    // divide by zero. Fall back to normalised linear interpolation.
    if (dot > 0.9995f) {
        const Quaternion r {
            a.w + t * (bSigned.w - a.w),
            a.x + t * (bSigned.x - a.x),
            a.y + t * (bSigned.y - a.y),
            a.z + t * (bSigned.z - a.z)
        };
        const float inv = 1.0f / std::sqrt(r.w*r.w + r.x*r.x + r.y*r.y + r.z*r.z);
        return { r.w*inv, r.x*inv, r.y*inv, r.z*inv };
    }

    const float theta    = std::acos(dot);           // half-angle
    const float sinTheta = std::sin(theta);
    const float wa       = std::sin((1.0f - t) * theta) / sinTheta;
    const float wb       = std::sin(        t  * theta) / sinTheta;

    return {
        wa * a.w + wb * bSigned.w,
        wa * a.x + wb * bSigned.x,
        wa * a.y + wb * bSigned.y,
        wa * a.z + wb * bSigned.z
    };
}


// ─── SimState ─────────────────────────────────────────────────────────────────
//
// Complete kinematic snapshot of one simulated body at a single point in time.
//
// Design notes:
//   - POD / trivially copyable — safe to memcpy, store in flat arrays.
//   - No pointers or handles — a SimState is self-contained data, not an entity.
//   - When the physics subsystem arrives, it reads a SimState and writes a new
//     one; the old one becomes "previous" automatically.
//   - Sized at 13 floats (52 bytes). Fits comfortably in a cache line (64 bytes)
//     alongside an entity ID or flags word.
// ─────────────────────────────────────────────────────────────────────────────

struct SimState {
    Vec3       position        {};   // world-space position         (metres)
    Vec3       velocity        {};   // linear velocity               (m/s)
    Quaternion orientation     {};   // body orientation              (unit quaternion)
    Vec3       angularVelocity {};   // angular velocity, body-space  (rad/s)
};

// Linearly interpolate between two kinematic states.
// alpha = 0 → previous state; alpha = 1 → current state.
// Called by the renderer with alpha = accumulator / FIXED_STEP to produce
// a visually smooth position even when the sim runs at a different rate.
[[nodiscard]] inline SimState interpolate(
    const SimState& prev,
    const SimState& curr,
    float           alpha) noexcept
{
    return {
        lerp (prev.position,        curr.position,        alpha),
        lerp (prev.velocity,        curr.velocity,        alpha),
        slerp(prev.orientation,     curr.orientation,     alpha),
        lerp (prev.angularVelocity, curr.angularVelocity, alpha)
    };
}


// ─── StateBuffer ──────────────────────────────────────────────────────────────
//
// Owns two SimState slots: the state committed at the end of the previous
// frame's simulation drain ("previous") and the state being built by the
// current frame's simulation steps ("current").
//
// Usage in the main loop:
//
//   m_state.commit();                      // previous ← current  (once/frame)
//   while (accumulator >= FIXED_STEP) {
//       simulate(FIXED_STEP);              // mutates m_state.current
//       accumulator -= FIXED_STEP;
//   }
//   const float alpha = accumulator / FIXED_STEP;
//   render(alpha);                         // reads both slots via interpolate()
//
// Why not a ring buffer or triple buffer?
// Two slots are sufficient here: the renderer reads "previous" and "current"
// synchronously on the same thread. Triple buffering adds value only when
// rendering runs on a separate thread — that upgrade path is clear.
// ─────────────────────────────────────────────────────────────────────────────

struct StateBuffer {
    SimState previous {};
    SimState current  {};

    // Copy current → previous. Call once per frame, before the sim drain.
    void commit() noexcept { previous = current; }
};

} // namespace cast