#pragma once
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <unistd.h>

namespace hive {
// Keep the temporary file on the same volume. The old layout stays in place
// until the complete replacement has been written, synced and closed.
template<class Writer>
bool replaceSettings(const std::string& path, Writer writeContents)
{
    if (path.empty()) return false;
    std::string temp = path + ".tmp.XXXXXX";
    const int fd = mkstemp(temp.data());
    if (fd < 0) return false;
    bool ready = writeContents(fd) && fsync(fd) == 0;
    if (close(fd) != 0) ready = false;
    if (ready && std::rename(temp.c_str(), path.c_str()) == 0) return true;
    std::remove(temp.c_str());
    return false;
}

inline bool writeAll(int fd, const char* bytes, size_t remaining)
{
    while (remaining > 0) {
        ssize_t count = write(fd, bytes, remaining);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) return false;
        bytes += count;
        remaining -= count;
    }
    return true;
}
}
