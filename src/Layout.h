#pragma once
#include <string>
#include <vector>
#include <algorithm>

namespace dock {
struct Slot {
    int q = 0;
    int r = 0;
    std::string path;
    int colour = -1; // -1 follows the theme, otherwise 0xRRGGBB
    std::string iconPath = {};
    int preset = -1;
    int gradient = 0;
};
inline void swapShortcuts(Slot& a, Slot& b) {
    std::swap(a.path, b.path);
    std::swap(a.iconPath, b.iconPath);
}
inline void clearShortcut(Slot& slot) {
    slot.path.clear();
    slot.iconPath.clear();
}
struct IconSize { float width, height; };
inline IconSize fitIcon(float width, float height, float side) {
    float scale = side / std::max(width, height);
    return {std::max(1.0f, width*scale), std::max(1.0f, height*scale)};
}
inline int validColour(int value) {
    return value >= 0 && value <= 0xffffff ? value : -1;
}
inline int background(const Slot& slot) {
    if (validColour(slot.colour) >= 0) return slot.colour;
    return slot.path.empty() ? 0xc8cfd5 : 0x36414d;
}
inline bool light(int rgb) {
    return 299*(rgb >> 16) + 587*((rgb >> 8)&255) + 114*(rgb&255) >= 140000;
}
using Grid = std::vector<Slot>;
inline bool canRemove(const Grid& grid, int index) {
    return grid.size() > 1 && index >= 0 && index < int(grid.size());
}
inline bool removeTile(Grid& grid, int index) {
    if (!canRemove(grid, index)) return false;
    grid.erase(grid.begin() + index);
    return true;
}
inline void ensureTile(Grid& grid) {
    if (grid.empty()) grid.emplace_back();
}
constexpr int directions[6][2] = {{1,0},{0,1},{-1,1},{-1,0},{0,-1},{1,-1}};
constexpr const char* names[] = {"Right","Lower right","Lower left","Left","Upper left","Upper right"};
inline Slot neighbor(const Slot& base, int side)
{
    return {base.q + directions[side][0], base.r + directions[side][1], ""};
}
inline bool vacant(const Grid& grid, const Slot& cell)
{
    return std::none_of(grid.begin(), grid.end(), [&](const Slot& s) {
        return s.q == cell.q && s.r == cell.r;
    });
}
inline bool extend(Grid& grid, int index, int side)
{
    if (grid.empty()) { grid.push_back({}); return true; }
    if (index < 0 || index >= int(grid.size()) || side < 0 || side >= 6) return false;
    Slot cell = neighbor(grid[index], side);
    if (!vacant(grid, cell)) return false;
    grid.push_back(cell);
    return true;
}
inline Slot next(const Grid& grid)
{
    for (const auto& s : grid)
        for (int side = 0; side < 6; ++side) {
            Slot cell = neighbor(s, side);
            if (vacant(grid, cell)) return cell;
        }
    return {};
}
struct Bounds {
    float x, y, halfWidth, halfHeight;
};
inline Bounds measure(const Grid& grid)
{
    if (grid.empty()) return {};
    int left = 2*grid.front().q + grid.front().r, right = left;
    int top = grid.front().r, bottom = top;
    for (const auto& s : grid) {
        int x = 2*s.q + s.r;
        left = std::min(left,x);
        right = std::max(right,x);
        top = std::min(top,s.r);
        bottom = std::max(bottom,s.r);
    }
    return {(left+right)*0.25f,(top+bottom)*0.5f,
        (right-left)*0.25f,(bottom-top)*0.5f};
}
}
