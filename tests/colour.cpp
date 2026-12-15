#include "../src/Layout.h"
#include <cassert>
#include <cstdio>
int main() {
    using namespace dock;
    Grid tiles{{0,0,"/boot/home",0x126734},{1,0,"",0xf1e2d3}};
    std::swap(tiles[0].path,tiles[1].path);
    assert(background(tiles[0])==0x126734 && background(tiles[1])==0xf1e2d3);
    tiles[1].path.clear();
    assert(background(tiles[1])==0xf1e2d3);
    assert(extend(tiles,1,0));
    assert(tiles.back().colour==-1 && background(tiles.back())==0xc8cfd5);
    tiles[0].colour=-1;
    tiles[0].path="/boot/home";
    assert(background(tiles[0])==0x36414d);
    assert(validColour(-2)==-1 && validColour(0x1000000)==-1);
    assert(validColour(0)==0 && validColour(0xffffff)==0xffffff);
    assert(light(0xffffff) && !light(0));
    puts("Colour tests passed");
}
