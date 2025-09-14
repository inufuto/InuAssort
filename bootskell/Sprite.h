#include "../Sprite.h"
#include "Movable.h"

namespace bootskell {

constexpr byte Sprite_Man = 0;
constexpr byte Sprite_Monster = 1;
constexpr byte Sprite_Block = 7;
constexpr byte Sprite_Point = 14;
constexpr byte SpriteCount = 18;

inline auto Revert(uint8_t index) {
    return SpriteCount - 1 - index;
}
inline void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    ::ShowSprite(Revert(pMovable->sprite), pMovable->x, pMovable->y + 8, pattern);
}
inline void HideSprite(uint8_t index) {
    ::HideSprite(Revert(index));
}

}