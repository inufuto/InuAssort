#include "Vram.h"
#include "Chars.h"

namespace battlot {

static const uint8_t PaletteValues[] = {
	0x00, 0x00, 0x00, 0x77, 0xcc, 0x88, 0x99, 0x33,
	0x00, 0xff, 0xbb, 0xbb, 0x22, 0x55, 0x00, 0x77,
	0xcc, 0xcc, 0xdd, 0xff, 0x99, 0xff, 0xff, 0xff,
	0x44, 0x44, 0x44, 0xdd, 0x99, 0x22, 0xff, 0x00,
	0x00, 0xff, 0xff, 0x00, 0x99, 0x55, 0x33, 0x11,
	0x77, 0x77, 0xff, 0x99, 0x55, 0xcc, 0xcc, 0xcc,
};
static const ColorElement ColorElements[] = {
    { 2, 12 }, // Fence
    { 4, 12 }, // Wall
    { 1, 15 }, // HardWall
    { 2, 11 }, // Meter
    { 0 }
};
extern const uint8_t MonoPattern[];
extern const uint8_t ColorPattern[];
extern const uint8_t SpritePattern[];


void InitVram() 
{
    InitializeColors(PaletteValues);
    
    auto c = MakeTileMono(Char_Ascii, ::AsciiPattern, 64, 7);
    c = MakeTileMono(c, ::LogoPattern, 16, 5);
    c = MakeTileMono(c, MonoPattern, ColorElements);
    MakeTileColor(c, ColorPattern, Char_End - Char_Color);

    memcpy(::SpritePattern, battlot::SpritePattern, SpritePatternSize * Pattern_End);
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

ptr<byte> Put2S(ptr<byte> pVram, constptr<byte> pChars)
{
    for (auto i = 0; i < 2; ++i) {
        for (auto j = 0; j < 2; ++j) {
            pVram = Put(pVram, *pChars);
            ++pChars;
        }
        pVram += VramRowSize - 2 * VramStep;
    }
    return pVram + 2 * VramStep - VramRowSize * 2;
}


}
