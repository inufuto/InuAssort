#pragma once
#include "Config.h"
#include "cate.h"

constexpr auto VramWidth = 40;
constexpr auto VramHeight = 25;
constexpr auto VramStep = 1;
constexpr auto VramRowSize = VramWidth;

static constexpr auto ColorCount = 16;
static constexpr auto PageCount = 2;

extern uint8_t Vram[VramWidth * VramHeight * PageCount];
extern uint8_t* pVramTop;

static constexpr auto TileWidth = 4;
static constexpr auto TileHeight = 8;
static constexpr auto TilePatternSize = TileWidth / 2 * TileHeight;
extern uint8_t TilePattern[];

static constexpr auto SpriteWidth = TileWidth * 2;
static constexpr auto SpriteHeight = TileHeight * 2;
static constexpr auto SpritePatternSize = SpriteWidth / 2 * SpriteHeight;
extern uint8_t SpritePattern[];

struct ColorElement {
    uint8_t count;
    uint8_t color; 
};

extern const uint8_t AsciiPattern[];
extern const uint8_t LogoPattern[];

static constexpr auto MaxSpriteCount = 40;
static constexpr auto MaxHorizontalSpriteCount = 8;
struct SpriteAttribute {
    uint8_t y;
    uint8_t x;
    uint8_t pattern;
};
extern SpriteAttribute SpriteAttributes[];

extern void InitNtsc();
extern void InitializeColors(const uint8_t* pPaletteValues);

extern uint8_t MakeTileMono(uint8_t c, const uint8_t* pSource, uint8_t count, uint8_t color);
extern uint8_t MakeTileMono(uint8_t c, const uint8_t* pSource, const ColorElement* pColorElements);
extern uint8_t MakeTileColor(uint8_t c, const byte* pSource, uint8_t count);
