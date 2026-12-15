#pragma once
#include <algorithm>
namespace hive {
enum Style { Flat, Raised, Perspective };
inline Style style(int value, bool legacyRaised) {
    return value >= Flat && value <= Perspective ? static_cast<Style>(value)
        : (legacyRaised ? Raised : Flat);
}
// A narrower rear edge and a taller near edge. Keep the original outer
// hexagon for the base, so adjoining cells and hit testing never move.
inline float faceScale(int vertex, float radius) {
    constexpr float inset[] = {0.75f,0.95f,3.2f,4.8f,4.3f,1.6f};
    return 1.0f - inset[vertex] / std::max(25.0f, radius);
}
inline int facet(int component, int side) {
    constexpr int light[] = {-24,-48,-38,-10,29,47};
    int amount = light[side];
    return amount < 0 ? component*(100+amount)/100
        : component+(255-component)*amount/100;
}
}
