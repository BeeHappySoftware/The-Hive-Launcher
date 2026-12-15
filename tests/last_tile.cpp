#include "../src/Layout.h"
#include <cassert>
#include <cstdio>
int main() {
    dock::Grid g;
    dock::ensureTile(g);
    assert(g.size()==1 && g[0].path.empty() && !dock::removeTile(g,0));
    g[0]={0,0,"/boot/home",123,"custom.png"};
    for(int s=0;s<6;++s) assert(dock::extend(g,0,s));
    assert(!dock::removeTile(g,-1) && !dock::removeTile(g,7));
    while(g.size()>1) assert(dock::removeTile(g,1));
    assert(!dock::canRemove(g,0) && !dock::removeTile(g,0));
    assert(g[0].path=="/boot/home" && g[0].iconPath=="custom.png");
    dock::clearShortcut(g[0]);
    assert(g.size()==1 && g[0].path.empty() && g[0].colour==123);
    assert(dock::extend(g,0,3) && dock::removeTile(g,0));
    assert(g.size()==1 && !dock::removeTile(g,0));
    puts("Last tile protection and empty layout recovery passed");
}
