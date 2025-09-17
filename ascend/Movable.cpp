#include "Movable.h"

namespace ascend {

bool IsNear(byte a, byte b)
{
    return static_cast<byte>(a - b + 1) < 3;
}


bool IsNearXY(ptr<Movable> p1, ptr<Movable> p2)
{
    return
        static_cast<byte>(p1->x - p2->x + 1) < 2 &&
        static_cast<byte>(p1->xd - p2->xd + CoordRate / 2) < CoordRate &&
        static_cast<byte>(p1->y - p2->y + 1) < 2 &&
        static_cast<byte>(p1->yd - p2->yd + CoordRate / 2) < CoordRate;
}

}