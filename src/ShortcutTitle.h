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
    if (slash == std::string::npos) return path;
    return path.substr(slash + 1, end - slash) + "\n" + path;
}
}
