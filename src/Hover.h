#pragma once
#include <algorithm>
#include <cstddef>
#include "Geometry.h"

namespace hive {
constexpr int hoverDuration = 100000; // Microseconds, ease out over 100 ms.

inline float hoverProgress(long long elapsed)
{
    float t = std::clamp(float(elapsed) / hoverDuration, 0.0f, 1.0f);
    return t * (2.0f - t);
}

struct HoverSize { float side, radius; };

// Only the painted face changes. The growth cap fits the 8 px frame margin.
inline HoverSize hoverSize(float pixels, float scale, float progress)
{
    const float growth = std::min(pixels * 0.20f, 8.0f) * progress;
    return {(pixels + growth) * scale,
        (hex::radius(pixels) + growth * 0.625f) * scale};
}

// Paint the hovered tile last without allocating a new ordering on every frame.
inline size_t paintIndex(size_t pass, size_t count, size_t hovered)
{
    if (hovered >= count || pass < hovered) return pass;
    return pass + 1 == count ? hovered : pass + 1;
}
}
