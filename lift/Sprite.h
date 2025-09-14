#include "../Sprite.h"
#include "Movable.h"

namespace lift {

constexpr byte Sprite_Man = 0;
constexpr byte Sprite_Monster = 1;
constexpr byte Sprite_Lift = 3;
constexpr byte Sprite_Point = 9;
constexpr byte SpriteCount = 13;

inline auto Revert(uint8_t index) {
    return SpriteCount - 1 - index;
}
inline void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    ::ShowSprite(Revert(pMovable->sprite), pMovable->x, pMovable->y, pattern);
}
inline void HideSprite(uint8_t index) {
    ::HideSprite(Revert(index));
}

}