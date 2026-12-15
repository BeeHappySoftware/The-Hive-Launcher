#pragma once
#include <algorithm>
#include <cmath>

namespace hex {
constexpr float root3 = 1.73205080757f;
constexpr float padding = 4;
constexpr float gap = 3;
constexpr int sizes[] = {16, 24, 32, 48, 64};
inline int nearest(float px) {
    int best = 0;
    for (int i = 1; i < 5; ++i)
        if (std::fabs(px - sizes[i]) < std::fabs(px - sizes[best])) best = i;
    return best;
}
// The limiting edge has unit normal (1/2, sqrt(3)/2).
inline float radius(float side) {
    return ((1 + root3) * side / 2 + 2 * padding) / root3;
}
inline float pitch(float side) { return radius(side) + gap / root3; }
struct FrameSize { float width, height; };
inline FrameSize compact(float side, float halfWidth, float halfHeight) {
    float span = 2 * pitch(side);
    return {std::min(3000.0f, std::ceil(span * root3 * (halfWidth + 0.5f)) + 16),
        std::min(2500.0f, std::ceil(span * (1.5f * halfHeight + 1)) + 16)};
}
inline float fit(float side, float w, float h, float x, float y) {
    return std::max(0.0f, std::min({1.0f, (w - 16) / (2 * pitch(side) * (x + root3/2)),
        (h - 16) / (2 * pitch(side) * (y + 1))}));
}
inline bool inside(float x, float y, float rad) {
    return std::fabs(x) <= root3*rad/2 && std::fabs(x) + root3*std::fabs(y) <= root3*rad;
}
}
