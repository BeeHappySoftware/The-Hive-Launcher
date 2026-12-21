#include "../src/Hover.h"
#include <cassert>
#include <cstdio>
int main()
{
    assert(hive::hoverProgress(-1)==0 && hive::hoverProgress(100001)==1);
    for (int px : hex::sizes) {
        for (float scale : {0.25f,0.5f,1.0f}) {
            const float rest = hex::radius(px)*scale;
            float last = px*scale;
            for (int ms=0; ms<=110; ++ms) {
                auto face = hive::hoverSize(px,scale,hive::hoverProgress(ms*1000));
                assert(face.side >= last && face.side <= (px+8)*scale);
                assert(face.radius + 2 <= rest+8);
                assert(face.radius*hex::root3/2 > face.side*(1+hex::root3)/4);
                last = face.side;
            }
            auto full = hive::hoverSize(px,scale,1);
            float y = (rest+full.radius)/2;
            assert(hex::inside(0,y,full.radius) && !hex::inside(0,y,rest));
            assert(last>px*scale);
        }
    }
    for (size_t n=1; n<=20; ++n) {
        for (size_t hot=0; hot<=n; ++hot) {
            bool seen[20]={};
            for (size_t pass=0; pass<n; ++pass) {
                size_t i=hive::paintIndex(pass,n,hot);
                assert(i<n && !seen[i]);
                seen[i]=true;
                if (hot<n && pass==n-1) assert(i==hot);
                if (hot==n) assert(i==pass);
            }
        }
    }
    puts("Hover sizing, timing, margins, click bounds and paint order passed");
}
