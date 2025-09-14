#include "Movable.h"
#include "Actor.h"

namespace cacorm {

const sbyte DirectionElements[] = {
    -1, 0,
    1,0,
    0,-1,
    0,1,
};


void SetDirection(ptr<Actor> pActor, byte direction)
{
    pActor->status = (pActor->status & ~Actor_DirectionMask) | direction;
    auto pElements = DirectionElements + direction;
    pActor->dx = *pElements;
    ++pElements;
    pActor->dy = *pElements;
}

}