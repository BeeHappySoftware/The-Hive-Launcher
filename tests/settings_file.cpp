#include "../src/SettingsFile.h"
#include <cassert>
#include <fstream>
#include <iostream>
int main()
{
    char dir[] = "hive-test-XXXXXX";
    assert(mkdtemp(dir));
    const std::string path = std::string(dir) + "/layout";
    auto readLayout = [&]() {
        std::ifstream input(path);
        std::string value;
        input >> value;
        return value;
    };
    assert(hive::replaceSettings(path, [](int fd) {
        return hive::writeAll(fd, "original", 8);
    }));
    assert(!hive::replaceSettings(path, [](int fd) {
        hive::writeAll(fd, "partial", 7);
        return false;
    }));
    assert(readLayout() == "original");
    assert(hive::replaceSettings(path, [](int fd) {
        return hive::writeAll(fd, "updated", 7);
    }));
    assert(readLayout() == "updated");
    assert(std::remove(path.c_str()) == 0);
    assert(rmdir(dir) == 0);
    std::cout << "Settings replacement and failed-write recovery passed\n";
}
