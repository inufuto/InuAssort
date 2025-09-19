#include <cstring>
#include "Vram.h"
#include "Chars.h"

namespace mazy {

constexpr auto PageSize = VramWidth * VramHeight;

static const uint8_t PaletteValues[] = {
	0x00, 0x00, 0x00, 0x5f, 0x3f, 0xdf, 0xff, 0x00,
	0x00, 0xff, 0x9f, 0xdf, 0x00, 0xff, 0x00, 0xbf,
	0xff, 0xff, 0xff, 0xff, 0x00, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x7f, 0x7f, 0x7f, 0x9f, 0x5f,
	0x3f, 0xdf, 0x7f, 0x7f, 0x00, 0x7f, 0x00, 0x00,
	0x5f, 0x9f, 0xdf, 0xbf, 0x9f, 0xbf, 0xbf, 0xbf,
};
static const ColorElement ColorElements[] = {
    { 1, 5 }, // Wall
    { 4, 7 }, // Goal
    { 4, 6 }, // Bang
    { 4, 7 }, // M
    { 4, 3 }, // A
    { 4, 6 }, // Z
    { 4, 2 }, // Y
    { 0 }
};
extern const uint8_t MonoPattern[];
extern const uint8_t ColorPattern[];
// extern const uint8_t SpritePattern[];

byte VisiblePage;
ptr<byte> pNextPage;

void InitVram() 
{
    InitializeColors(PaletteValues);
    
    auto c = MakeTileMono(Char_Ascii, ::AsciiPattern, 64, 7);
    // c = MakeTileMono(c, ::LogoPattern, 16, 5);
    c = MakeTileMono(c, MonoPattern, ColorElements);
    MakeTileColor(c, ColorPattern, Char_End - Char_Color);

    // memcpy(::SpritePattern, mazy::SpritePattern, SpritePatternSize * Pattern_End);
}

void ClearScreen()
{
    memset(Vram, 0, PageSize * 2);
    VisiblePage = 0;
    pVramTop = Vram;
    pNextPage = Vram + PageSize;
}

ptr<byte> Put(ptr<byte> pVram, byte c)
{
    pVram[0] = c;
    pVram[PageSize] = c;
    return pVram + 1;
}

void SwitchPage()
{
    VisiblePage ^= 1;
    if (VisiblePage != 0) {
        pVramTop = Vram + PageSize;
        pNextPage = Vram;
    }
    else {
        pVramTop = Vram;
        pNextPage = Vram + PageSize;
    }
}

ptr<byte> Put2C(ptr<byte> pVram, byte c)
{
    for (auto i = 0; i < 2; ++i) {
        for (auto j = 0; j < 2; ++j) {
            pVram = Put(pVram, c);
            ++c;
        }
        pVram += VramWidth - 2 * VramStep;
    }
    return pVram - VramRowSize * 2 + 2 * VramStep;
}

}
