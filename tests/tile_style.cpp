#include "../src/TileStyle.h"
#include <cassert>
#include <cstdio>
using namespace dock;
int main() {
    Grid ring{{0,0,""}};
    for(int i=0;i<6;++i) assert(extend(ring,0,i));
    for(int k=0;k<15625;++k) {
        int bits=k;
        for(int i=1;i<=6;++i) {ring[i].preset=bits%5;bits/=5;}
        auto range=limits(ring,0,2);
        assert(range.low<=range.high);
        for(int v=0;v<5;++v) {
            bool legal=true;
            for(int i=1;i<=6;++i) legal &= std::abs(v-ring[i].preset)<=2;
            assert(legal==(v>=range.low && v<=range.high));
        }
    }
    for(int base=0;base<5;++base) {
        Grid gap{{-1,0,""},{1,0,""}};
        gap[0].preset=0;gap[1].preset=4;
        assert(extend(gap,0,0));
        fitNew(gap,base);
        assert(indexOf(gap.back(),base)==2);
        gap.back().gradient=3;
        gap[0].path="one";
        swapShortcuts(gap[0],gap.back());
        assert(gap.back().gradient==3 && indexOf(gap.back(),base)==2);
        for(int j=0;j<5;++j) {
            Grid copy=gap;
            shift(copy,base,j);
            for(const auto& cell:copy)
                assert(std::abs(indexOf(cell,j)-indexOf(copy.back(),j))<=2);
        }
    }
    Grid mixed{{0,0,""},{1,0,""}};
    int base = 2;
    applyStyle(mixed,base,0,0,1);
    applyStyle(mixed,base,1,4,2);
    assert(indexOf(mixed[1],base)==2 && mixed[1].gradient==2);
    applyStyle(mixed,base,-1,keepSize,3);
    assert(indexOf(mixed[0],base)==0 && mixed[1].gradient==3);
    applyStyle(mixed,base,-1,4,keepFill);
    assert(base==4 && mixed[0].preset==-1 && mixed[0].gradient==3);
    Grid legacy{{0,0,""},{1,0,""}};
    normalise(legacy,3);
    assert(largest(legacy,3)==3 && legacy[0].gradient==0);
    legacy[0].preset=0;legacy[1].preset=4;legacy[1].gradient=86;
    normalise(legacy,2);
    assert(std::abs(indexOf(legacy[0],2)-indexOf(legacy[1],2))<=2 && !legacy[1].gradient);
    puts("All 15,625 six-neighbour combinations, gap filling, zoom and recovery passed");
}
