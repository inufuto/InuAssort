#include "../Sprite.h"
#include "Movable.h"

namespace aerial {

constexpr byte Sprite_MyFighter = 0;
constexpr byte Sprite_EnemyFighter = 1;
constexpr byte Sprite_GroundEnemy = 5;
constexpr byte Sprite_MyBullet = 9;
constexpr byte Sprite_EnemyBullet = 12;
constexpr byte Sprite_Bang = 16;
constexpr byte Sprite_Item = 22;
constexpr byte SpriteCount = 23;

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