#include "Sprite.h"
#include "Vram.h"
#include "Stage.h"

namespace ascend {

inline auto Revert(uint8_t index) {
    return SpriteCount - 1 - index;
}

void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    auto y = (pMovable->y - topY) * CoordRate + static_cast<sbyte>(pMovable->yd) + dotOffset;
    if (y > -CoordRate * 2 && y < CoordRate * WindowHeight) {
        ::ShowSprite(
            Revert(pMovable->sprite), 
            pMovable->x * CoordRate + pMovable->xd, 
            y,
            pattern
        );
    }
    else {
        HideSprite(pMovable->sprite);
    }
}

void HideSprite(uint8_t index) 
{
    ::HideSprite(Revert(index));
}

}
