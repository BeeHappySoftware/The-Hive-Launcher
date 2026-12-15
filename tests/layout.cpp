#include "../src/Layout.h"
#include <cassert>
#include <cmath>
#include <cstdio>
int main() {
    using namespace dock;
    Grid grid;
    assert(extend(grid,-1,-1));
    grid.front().path = "original";
    for (int side=0; side<6; ++side) {
        assert(extend(grid,0,side));
        assert(!extend(grid,0,side));
        auto s = grid.back();
        assert(s.q*s.q+s.q*s.r+s.r*s.r==1);
        assert(s.path.empty());
    }
    assert(grid.size()==7 && grid.front().path=="original");
    assert(!extend(grid,0,6) && !extend(grid,8,0));
    assert(vacant(grid,next(grid)));
    grid.erase(grid.begin());
    for (int i=0; i<6; ++i) {
        assert(extend(grid,i,(i+3)%6));
        assert(grid.back().q==0 && grid.back().r==0);
        grid.pop_back();
    }
    grid.clear();
    assert(extend(grid,-1,-1));
    for (int i=0; i<165; ++i) assert(extend(grid,i,0));
    auto b=measure(grid);
    assert(b.x==82.5f && b.halfWidth==82.5f && b.halfHeight==0);
    grid.erase(grid.begin(),grid.end()-1);
    assert(measure(grid).x==165 && measure(grid).halfWidth==0);
    puts("Layout tests passed");
}
