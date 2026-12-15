#include "../src/Layout.h"
#include <cassert>
#include <cstdio>
int main() {
    using namespace dock;
    Slot a{0,0,"/boot/home",0xff0044,"/images/home.png"};
    Slot b{1,0,"/app",0x334455,"/images/app.png"};
    Slot empty;
    swapShortcuts(a,b);
    assert(a.iconPath=="/images/app.png" && a.path=="/app" && a.colour==0xff0044);
    swapShortcuts(b,empty);
    assert(b.iconPath.empty() && b.path.empty() && b.colour==0x334455);
    assert(empty.iconPath=="/images/home.png" && empty.path=="/boot/home");
    clearShortcut(a);
    assert(a.path.empty() && a.iconPath.empty() && a.colour==0xff0044);
    assert(fitIcon(128,64,32).height==16 && fitIcon(64,128,32).width==16);
    assert(fitIcon(64,64,32).width==32 && fitIcon(1,512,16).width==1);
    puts("Custom icon tests passed");
}
