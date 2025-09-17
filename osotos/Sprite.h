#include "../Sprite.h"
#include "Movable.h"

namespace osotos {

constexpr byte Sprite_Man = 0;
constexpr byte Sprite_Monster = 1;
constexpr byte Sprite_Block = 5;
constexpr byte Sprite_Point = 9;
constexpr byte Sprite_End = 13;

inline auto Revert(uint8_t index) {
    return Sprite_End - 1 - index;
}
inline void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    ::ShowSprite(Revert(pMovable->sprite), pMovable->x, pMovable->y, pattern);
}
inline void HideSprite(uint8_t index) {
    ::HideSprite(Revert(index));
}

}
