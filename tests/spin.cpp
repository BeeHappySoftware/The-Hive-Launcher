#include "../src/Spin.h"
#include <cassert>
#include <cstdio>

int main()
{
    assert(hive::spinAngle(-1)==0);
    assert(hive::spinAngle(hive::spinDuration+1)==hive::fullTurn);
    double last = 0;
    for (int ms=0; ms<=320; ++ms) {
        double angle=hive::spinAngle(ms*1000);
        assert(angle>=last && angle<=hive::fullTurn);
        last=angle;
        for (double x : {0., 15.5, 123.25, 2990.})
            for (double y : {0., 32.5, 2490.}) {
                auto p=hive::spinCentre(x,y,angle);
                assert(std::abs(std::cos(angle)*p.x-std::sin(angle)*p.y-x)<1e-8);
                assert(std::abs(std::sin(angle)*p.x+std::cos(angle)*p.y-y)<1e-8);
            }
    }
    assert(last==hive::fullTurn);
    puts("Spin timing, full turn and fixed centre passed");
}
