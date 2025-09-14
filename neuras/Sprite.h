#include "../cate.h"
#include "../Sprite.h"
#include "Vram.h"

namespace neuras {

constexpr byte Sprite_Solver = 0;
constexpr byte Sprite_Monster = 1;
constexpr byte Sprite_Card = 5;
constexpr byte SpriteCount = 6;

inline void ShowSprite(uint8_t index, uint8_t x, uint8_t y, uint8_t pattern)
{
    ::ShowSprite(index, x, y + StageTop * TileHeight, pattern);
}

}