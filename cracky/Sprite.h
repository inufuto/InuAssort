#include "../Sprite.h"
#include "Movable.h"

namespace cracky {

constexpr byte Sprite_Man = 0;
constexpr byte Sprite_Monster = 1;
// constexpr byte SpriteCount = 5;

inline void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    ::ShowSprite(pMovable->sprite, pMovable->x, pMovable->y, pattern);
}

}