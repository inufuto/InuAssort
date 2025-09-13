#pragma once
#include <cstring>
#include <stdint.h>
#include "cate.h"

constexpr auto VramWidth = 40;
constexpr auto VramHeight = 25;
constexpr auto VramStep = 1;
constexpr auto VramRowSize = VramWidth;

static constexpr auto ColorCount = 16;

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
extern uint8_t Vram[];

extern uint8_t MakeTileMono(uint8_t c, const uint8_t* pSource, uint8_t count, uint8_t color);
extern uint8_t MakeTileMono(uint8_t c, const uint8_t* pSource, const ColorElement* pColorElements);
extern uint8_t MakeTileColor(uint8_t c, const byte* pSource, uint8_t count);

extern void ClearScreen();
inline ptr<byte> Put(ptr<byte> pVram, byte c) {
    *pVram++ = c;
    return pVram;
}
inline ptr<byte> VramPtr(byte x, byte y) {
    return Vram + y * VramWidth + x;
}
inline ptr<byte> PrintC(ptr<byte> pVram, byte c) {
    return Put(pVram, c - 0x20);
}
extern ptr<byte> PrintS(ptr<byte> pVram, constptr<char> p);
extern void Put2C(ptr<byte> pVram, byte c);
