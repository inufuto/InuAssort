#include "../Sprite.h"
#include "Movable.h"

namespace yewdow {

constexpr byte Sprite_Man = 0;
constexpr byte Sprite_Monster = 1;
constexpr byte Sprite_Car = 3;
constexpr byte Sprite_Point = 5;
constexpr byte Sprite_End = 7;

inline auto Revert(uint8_t index) {
    return Sprite_End - 1 - index;
}
inline void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    int16_t x = pMovable->x;
    if ((pattern & 0x80) != 0) {
        pattern &= 0x7f;
        x = static_cast<int8_t>(x);
    }
    ::ShowSprite(Revert(pMovable->sprite), x, pMovable->y + 8, pattern);
}
inline void HideSprite(uint8_t index) {
    ::HideSprite(Revert(index));
}

}