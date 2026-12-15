#include "../src/Geometry.h"
#include <cassert>
#include <cstdio>
int main() {
    using namespace hex;
    for (int i=0; i<5; ++i) {
        float s = sizes[i], r = radius(s);
        assert(nearest(s)==i);
        float clearance = r*root3/2 - s*(1+root3)/4;
        assert(std::fabs(clearance-4)<0.001);
        assert(std::fabs(root3*(pitch(s)-r)-3)<0.001);
        for (int x : {-1,1}) for (int y : {-1,1}) {
            assert(inside(x*s/2,y*s/2,r));
            assert(!inside(x*r/2,y*r,r));
        }
        assert(!inside(pitch(s)*root3/2,0,r));
        assert(fit(s,1000,1000,root3,1.5f)==1);
        float a = fit(s,120,110,root3,1.5f);
        assert(a>0 && a<=1 && a*pitch(s)*5<=94.001f);
        assert(a*pitch(s)*3*root3<=104.001f);
        std::printf("%.0f px -> %.2f x %.2f\n",s,r*root3,r*2);
    }
    assert(fit(32,190,180,root3,1.5f)==1);
    assert(nearest(0)==0 && nearest(80)==4);
}
