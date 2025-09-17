#include "../Sprite.h"

namespace cavit {

constexpr byte Sprite_Box = 0;
constexpr byte Sprite_Man = 5;
constexpr byte Sprite_Ghost = 6;
constexpr byte Sprite_Chaser = 8;
constexpr byte Sprite_Rock = 12;
constexpr byte Sprite_Point = 16;
constexpr byte Sprite_End = 20;

inline auto Revert(uint8_t index) {
    return Sprite_End - 1 - index;
}
inline void ShowSprite(byte index, byte x, byte y, byte pattern)
{
    ::ShowSprite(Revert(index), x, y + 8, pattern);
}
inline void HideSprite(uint8_t index) {
    ::HideSprite(Revert(index));
}

}