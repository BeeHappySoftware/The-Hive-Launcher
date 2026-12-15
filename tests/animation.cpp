#include "../src/BeeFrames.h"
#include <zlib.h>
#include <cassert>
#include <cstdio>
int main() {
    static unsigned char pixels[384*216*4];
    static_assert(sizeof(beeFrames)/sizeof(beeFrames[0]) == 30);
    for (auto frame : beeFrames) {
        uLongf length = sizeof(pixels);
        int status = uncompress(pixels, &length,
            reinterpret_cast<const Bytef*>(frame.bytes), frame.length);
        assert(status == Z_OK && length == sizeof(pixels));
    }
    puts("All 30 About frames decoded");
}
