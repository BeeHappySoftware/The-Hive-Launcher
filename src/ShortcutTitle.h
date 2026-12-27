#pragma once
#include <string>

namespace hive {
// Derive the title on demand so it follows the shortcut after a swap.
inline std::string shortcutTip(const std::string& path)
{
    if (path.empty()) return "Add application or file";
    const auto end = path.find_last_not_of('/');
    if (end == std::string::npos) return "/";
    const auto slash = path.rfind('/', end);
    const auto start = slash == std::string::npos ? 0 : slash + 1;
    return path.substr(start, end - start + 1);
}
}
