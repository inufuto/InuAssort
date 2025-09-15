#include "Sprite.h"
#include "Ntsc.h"

constexpr auto InvalidY = 200;

void HideAllSprites()
{
    for (auto pSprite = SpriteAttributes; pSprite < SpriteAttributes + MaxSpriteCount; ++pSprite) {
        pSprite->y = InvalidY;
    }
}


void ShowSprite(uint8_t index, int16_t x, uint8_t y, uint8_t pattern)
{
    auto pSprite = SpriteAttributes + index;
    pSprite->x = x >> 1;
    pSprite->y = y;
    pSprite->pattern = pattern;
}


void HideSprite(uint8_t index)
{
    auto pSprite = SpriteAttributes + index;
    pSprite->y = InvalidY;
}
