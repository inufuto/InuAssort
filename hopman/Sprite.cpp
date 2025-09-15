#include "Sprite.h"
#include "Vram.h"

namespace hopman {

inline auto Revert(uint8_t index) {
    return Sprite_End - 1 - index;
}

void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    auto x = (pMovable->x - LeftX) * CoordRate + pMovable->xd - DotOffset;
    if (x > -CoordRate * 2 && x < CoordRate * WindowWidth) {
        ::ShowSprite(
            Revert(pMovable->sprite), 
            x, 
            pMovable->y + CoordRate * 2,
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
