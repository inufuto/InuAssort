#include "Vram.h"
#include "Chars.h"

namespace cracky {

static const uint8_t PaletteValues[] = {
	0x00, 0x00, 0x00, 0x5f, 0x3f, 0xdf, 0xff, 0x00,
	0x00, 0xdf, 0x9f, 0xdf, 0x00, 0xff, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0x00, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x7f, 0x7f, 0x7f, 0xdf, 0x9f,
	0x00, 0xbf, 0x5f, 0x5f, 0x00, 0x7f, 0x00, 0x00,
	0x8c, 0xea, 0xff, 0xdf, 0x3f, 0xbf, 0xbf, 0xbf,
};
static const ColorElement ColorElements[] = {
    { 8, 15 },
    { 1, 15 },
    { 2, 10 },
    { 4, 14 },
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

    memcpy(::SpritePattern, cracky::SpritePattern, SpritePatternSize * Pattern_End);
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
