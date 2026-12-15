#include "../src/Geometry.h"
#include "../src/Layout.h"
#include <cassert>
#include <cstdio>
int main() {
    dock::Grid grid{{0,0,""}};
    for (int i=0; i<=6; ++i) {
        auto box=dock::measure(grid);
        for (int px : hex::sizes) {
            auto size=hex::compact(px, box.halfWidth, box.halfHeight);
            assert(hex::fit(px,size.width,size.height,hex::root3*box.halfWidth,
                1.5f*box.halfHeight) > 0.9999f);
            assert(size.width > 16 && size.height > 16);
        }
        if (i<6) assert(dock::extend(grid,0,i));
    }
    auto cap=hex::compact(64,10000,10000);
    assert(cap.width==3000 && cap.height==2500);
    puts("Compact replicant frame tests passed");
}
