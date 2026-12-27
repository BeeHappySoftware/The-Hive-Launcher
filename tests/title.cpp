#include "../src/ShortcutTitle.h"
#include <cassert>
#include <cstdio>

int main()
{
    using hive::shortcutTip;
    assert(shortcutTip("") == "Add application or file");
    assert(shortcutTip("/") == "/");
    assert(shortcutTip("Tracker") == "Tracker");
    assert(shortcutTip("/boot/apps/Tracker") == "Tracker\n/boot/apps/Tracker");
    assert(shortcutTip("/boot/home/My Files/") == "My Files\n/boot/home/My Files/");
    assert(shortcutTip("/work/café.pdf") == "café.pdf\n/work/café.pdf");
    assert(shortcutTip("/work/a") != shortcutTip("/home/a"));
    puts("Hover titles, paths, folders, empty tiles and UTF-8 passed");
}
