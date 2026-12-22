#pragma once
#include <algorithm>
#include <cmath>

namespace hive {
constexpr long long spinDuration = 320000;
constexpr double fullTurn = 6.283185307179586;

// Ease out, then return to the exact untransformed bitmap.
inline double spinAngle(long long elapsed)
{
    const double t = std::clamp(double(elapsed) / spinDuration, 0.0, 1.0);
    return fullTurn * t * (2.0 - t);
}

struct SpinCentre { double x, y; };

// RotateBy turns the view around its origin. Apply the inverse rotation
// to the bitmap centre first, keeping the icon anchored to its tile.
inline SpinCentre spinCentre(double x, double y, double radians)
{
    const double c = std::cos(radians), s = std::sin(radians);
    return {c*x + s*y, c*y - s*x};
}
}
