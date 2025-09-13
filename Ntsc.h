#pragma once
#include "Config.h"
#include "cate.h"
#include "Vram.h"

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
