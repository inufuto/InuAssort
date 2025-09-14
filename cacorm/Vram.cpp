#include "Vram.h"
#include "Chars.h"

namespace cacorm {

static const uint8_t PaletteValues[] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00,
	0x00, 0xdd, 0x99, 0xdd, 0x00, 0xff, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xdd, 0x33, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x77, 0x77, 0x77, 0x99, 0x55,
	0x33, 0xbb, 0x55, 0x55, 0x00, 0x77, 0x00, 0x00,
	0x55, 0x99, 0xff, 0xdd, 0x33, 0xbb, 0xbb, 0xbb,
};
static const ColorElement ColorElements[] = {
    { 2, 1 },
    { 4, 13 },
    { 4, 14 },
    { 0 }
};
extern const uint8_t MonoPattern[];
extern const uint8_t ColorPattern[];
extern const uint8_t LinePattern[];
extern const uint8_t SpritePattern[];


void InitVram() 
{
    InitializeColors(PaletteValues);
    
    auto c = MakeTileMono(Char_Ascii, ::AsciiPattern, 64, 7);
    c = MakeTileMono(c, ::LogoPattern, 16, 5);
    c = MakeTileMono(c, MonoPattern, ColorElements);
    c = MakeTileMono(c, LinePattern, 8, 7);
    c = MakeTileMono(c, LinePattern, 8, 2);
    MakeTileColor(c, ColorPattern, Char_End - Char_Color);

    memcpy(::SpritePattern, cacorm::SpritePattern, SpritePatternSize * Pattern_End);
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

void Put2CXY(byte x, byte y, byte c)
{
    Put2C(VramPtr(x, y), c);
}


void Put2SXY(byte x, byte y, constptr<byte> pChars)
{
    auto pVram = VramPtr(x, y);
    for (auto i = 0; i < 2; ++i) {
        for (auto j = 0; j < 2; ++j) {
            Put(pVram, *pChars);
            ++pChars;
            pVram += VramStep;
        }
        pVram += VramRowSize - 2 * VramStep;
    }
}


void Erase2XY(byte x, byte y)
{
    Erase2(VramPtr(x, y));
}

}
