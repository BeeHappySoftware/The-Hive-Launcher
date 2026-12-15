#pragma once
#include "Layout.h"
#include "Geometry.h"
namespace dock {
inline int indexOf(const Slot& cell, int base) {
    return cell.preset < 0 || cell.preset > 4 ? base : cell.preset;
}
inline bool adjacent(const Slot& a,const Slot& b) {
    int x=a.q-b.q, y=a.r-b.r;
    return std::max({std::abs(x),std::abs(y),std::abs(x+y)})==1;
}
struct Range { int low=0,high=4; };
inline Range limits(const Grid& g,int tile,int base) {
    Range range;
    for (const Slot& n:g) if (adjacent(n,g[tile])) {
        int v=indexOf(n,base);
        range.low=std::max(range.low,v-2);
        range.high=std::min(range.high,v+2);
    }
    return range;
}
// The last option in each menu means "keep existing". An explicit
// whole-hive size resets tile overrides, but changing only fill must not.
constexpr int keepSize = 5;
constexpr int keepFill = 4;
inline void applyStyle(Grid& grid, int& base, int tile, int size, int fill)
{
    const bool changeSize = size >= 0 && size < keepSize;
    const bool changeFill = fill >= 0 && fill < keepFill;
    if (tile == -1) {
        if (changeSize) base = size;
        for (Slot& cell : grid) {
            if (changeSize) cell.preset = -1;
            if (changeFill) cell.gradient = fill;
        }
        return;
    }
    if (tile < 0 || tile >= static_cast<int>(grid.size())) return;
    const auto range = limits(grid, tile, base);
    if (size >= range.low && size <= range.high)
        grid[tile].preset = size == base ? -1 : size;
    if (changeFill) grid[tile].gradient = fill;
}

// With five sizes and a two-step limit, the middle size is always legal.
inline void fitNew(Grid& g,int base) {
    if (g.empty()) return;
    auto range=limits(g,int(g.size())-1,base);
    int value=std::clamp(base,range.low,range.high);
    g.back().preset=value==base ? -1 : value;
}
inline void normalise(Grid& g,int base) {
    for (int i=0;i<int(g.size());++i) {
        auto range=limits(g,i,base);
        int value=std::clamp(indexOf(g[i],base),range.low,range.high);
        g[i].preset=value==base ? -1 : value;
        if (g[i].gradient<0 || g[i].gradient>3) g[i].gradient=0;
    }
}
inline void shift(Grid& g,int oldBase,int newBase) {
    for (auto& cell:g) if (cell.preset>=0)
        cell.preset=std::clamp(cell.preset+newBase-oldBase,0,4);
}
inline int largest(const Grid& g,int base) {
    int result=0;
    for (const auto& tile:g) result=std::max(result,indexOf(tile,base));
    return result;
}
}
