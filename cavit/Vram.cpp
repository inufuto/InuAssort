#include "Vram.h"
#include "Chars.h"

namespace cavit {

static const uint8_t PaletteValues[] = {
	0x00, 0x00, 0x00, 0x55, 0x33, 0xdd, 0xff, 0x00,
	0x00, 0xdd, 0x99, 0xdd, 0x00, 0xff, 0x00, 0x99,
	0x99, 0xdd, 0xff, 0xff, 0x00, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x77, 0x77, 0x77, 0x99, 0x55,
	0x33, 0xbb, 0x55, 0x55, 0xff, 0xdd, 0x77, 0x00,
	0x55, 0x99, 0xff, 0xbb, 0x00, 0xbb, 0xbb, 0xbb,
};
static const ColorElement ColorElements[] = {
    { 2, 0xac }, // Soil
    { 9, 12 }, // Wall
    { 1, 0x9f }, // Bedrock
    { 0 }
};
extern const uint8_t MonoPattern[];
extern const uint8_t ColorPattern[];
extern const uint8_t SpritePattern[];


void InitVram() 
{
    InitializeColors(PaletteValues);
    
    auto c = MakeTileMono(Char_Ascii, ::AsciiPattern, 64, 7);
    c = MakeTileMono(c, ::LogoPattern, 16, 12);
    c = MakeTileMono(c, MonoPattern, ColorElements);
    MakeTileColor(c, ColorPattern, Char_End - Char_Color);

    memcpy(::SpritePattern, cavit::SpritePattern, SpritePatternSize * Pattern_End);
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
