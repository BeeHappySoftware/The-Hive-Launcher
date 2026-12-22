#include <initializer_list>
#include "../src/Drag.h"
#include <cassert>
#include <cstdio>
int main()
{
    using namespace hive;
    assert(!moved(2,2) && moved(3,4));
    for (bool dragged : {true,false}) {
        assert(releaseAction(2,3,true,dragged)==Release::Transfer);
        assert(releaseAction(2,3,false,dragged)==Release::Cancel);
        assert(releaseAction(2,-1,true,dragged)==Release::Cancel);
        assert(releaseAction(-1,1,true,dragged)==Release::Cancel);
    }
    assert(releaseAction(2,2,true,true)==Release::Cancel);
    assert(releaseAction(2,2,true,false)==Release::Activate);
    assert(releaseAction(2,2,false,false)==Release::Activate);
    puts("Click, fast transfer, return-to-source and outside cancellation passed");
}
