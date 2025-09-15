#include "../Sprite.h"

namespace battlot {

constexpr byte CoordShift = 3;
constexpr byte CoordRate = 1 << CoordShift;
constexpr byte CoordMask = CoordRate - 1;

constexpr byte Sprite_MyRobo = 0;
constexpr byte Sprite_EnemyRobo = 1;
constexpr byte Sprite_MyBullet = 5;
constexpr byte Sprite_EnemyBullet = 7;
constexpr byte Sprite_Bang = 13;
constexpr byte SpriteCount = 21;

inline auto Revert(uint8_t index) {
    return SpriteCount - 1 - index;
}
inline void ShowSprite(byte index, byte x, byte y, sbyte pattern)
{
    ::ShowSprite(Revert(index), x, y, pattern);
}
inline void HideSprite(uint8_t index) {
    ::HideSprite(Revert(index));
}

}