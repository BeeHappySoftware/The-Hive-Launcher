#pragma once
#include <cmath>

namespace hive {
enum class Release { Cancel, Activate, Transfer };

inline bool moved(float dx, float dy)
{
    return std::hypot(dx, dy) >= 5.0f;
}

// A quick press/release can arrive without an intervening MouseMoved.
// The final target still determines whether to move or swap the shortcut.
inline Release releaseAction(int from, int to, bool occupied, bool dragged)
{
    if (from < 0 || to < 0) return Release::Cancel;
    if (from != to) return occupied ? Release::Transfer : Release::Cancel;
    return dragged ? Release::Cancel : Release::Activate;
}
}
