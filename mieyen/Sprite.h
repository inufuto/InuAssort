#include "../Sprite.h"
#include "Movable.h"

namespace mieyen {

constexpr byte Sprite_Man = 0;
constexpr byte Sprite_Monster = 1;
constexpr byte Sprite_Fire = 5;
constexpr byte Sprite_Point = 9;
constexpr byte Sprite_End = 13;

inline auto Revert(uint8_t index) {
    return Sprite_End - 1 - index;
}
inline void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    ::ShowSprite(Revert(pMovable->sprite), pMovable->x, pMovable->y + 8, pattern);
}
inline void HideSprite(uint8_t index) {
    ::HideSprite(Revert(index));
}

}