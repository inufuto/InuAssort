#pragma once
#include "Config.h"
#include "cate.h"
#include "Vram.h"

static constexpr auto ColorCount = 16;

static constexpr auto TileWidth = 4;
static constexpr auto TileHeight = 8;
static constexpr auto TilePatternSize = TileWidth / 2 * TileHeight;

extern uint8_t TilePattern[];

static constexpr auto SpriteWidth = TileWidth * 2;
static constexpr auto SpriteHeight = TileHeight * 2;
static constexpr auto SpritePatternSize = SpriteWidth / 2 * SpriteWidth;

extern uint8_t SpritePattern[];

static constexpr auto MaxSpriteCount = 32;
static constexpr auto MaxHorizontalSpriteCount = 8;
struct SpriteAttribute {
    uint8_t y;
    uint8_t x;
    uint8_t pattern;
};
extern SpriteAttribute SpriteAttributes[];

extern void InitNtsc();
extern void InitializeColors(const uint8_t* pPaletteValues);
