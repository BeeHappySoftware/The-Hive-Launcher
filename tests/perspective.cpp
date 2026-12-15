#include "../src/Perspective.h"
#include "../src/Geometry.h"
#include <cassert>
#include <cstdio>
int main() {
    using namespace hive;
    assert(style(-1,true)==Raised && style(-1,false)==Flat);
    assert(style(2,false)==Perspective && style(0,true)==Flat);
    for(int px:hex::sizes) {
        float r=hex::radius(px);
        assert(faceScale(0,r)>faceScale(4,r) && faceScale(1,r)>faceScale(3,r));
        for(int i=0;i<6;++i) {
            assert(faceScale(i,r)>0.8f && faceScale(i,r)<1);
            for(int c=0;c<=255;++c) assert(facet(c,i)>=0 && facet(c,i)<=255);
        }
    }
    puts("Perspective and legacy style tests passed");
}
