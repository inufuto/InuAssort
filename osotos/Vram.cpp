#include "Vram.h"
#include "Chars.h"

namespace osotos {

static const uint8_t PaletteValues[] = {
	0x00, 0x00, 0x00, 0x55, 0x00, 0xff, 0xff, 0x00,
	0x00, 0xff, 0xbb, 0xff, 0x00, 0xff, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0x00, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x99, 0x44, 0x44, 0xff, 0xbb,
	0x55, 0xbb, 0x55, 0x55, 0x00, 0x55, 0x00, 0x00,
	0x55, 0xbb, 0xff, 0xff, 0x55, 0xbb, 0xbb, 0xbb,
};
static const ColorElement ColorElements[] = {
    { 1, 9 }, // Floor
    { 2, 10 }, // Ladder
    { 4, 6 }, // Item
    { 0 }
};
extern const uint8_t MonoPattern[];
extern const uint8_t ColorPattern[];
extern const uint8_t SpritePattern[];


void InitVram() 
{
    InitializeColors(PaletteValues);
    
    auto c = MakeTileMono(Char_Ascii, ::AsciiPattern, 64, 7);
    c = MakeTileMono(c, ::LogoPattern, 16, 10);
    c = MakeTileMono(c, MonoPattern, ColorElements);
    MakeTileColor(c, ColorPattern, Char_End - Char_Color);

    memcpy(::SpritePattern, osotos::SpritePattern, SpritePatternSize * Pattern_End);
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

ptr<byte> Erase2(ptr<byte> pVram)
{
    for (auto i = 0; i < 2; ++i) {
        for (auto j = 0; j < 2; ++j) {
            pVram = Put(pVram, Char_Space);
        }
        pVram += VramRowSize - 2 * VramStep;
    }
    return pVram + 2 * VramStep - VramRowSize * 2;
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
