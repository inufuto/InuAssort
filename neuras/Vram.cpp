#include "Vram.h"
#include "Chars.h"

namespace neuras {

static const uint8_t PaletteValues[] = {
	0x00, 0x00, 0x00, 0x55, 0x33, 0xdd, 0xff, 0x00,
	0x00, 0xdd, 0x99, 0xdd, 0x00, 0xff, 0x00, 0x00,
	0xff, 0xdd, 0xff, 0xdd, 0x33, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x77, 0x77, 0x77, 0x99, 0x55,
	0x33, 0xbb, 0x55, 0x55, 0x00, 0x77, 0x00, 0x00,
	0x55, 0x99, 0xff, 0xdd, 0x33, 0xbb, 0xbb, 0xbb,
};
static const ColorElement ColorElements[] = {
    { 16, 1 },
    { 4, 7 },
    { 4, 5 },
    { 4, 14 },
    { 4, 3 },
    { 4, 5 },
    { 4, 6 },
    { 0 }
};
extern const uint8_t MonoPattern[];
extern const uint8_t ColorPattern[];
extern const uint8_t MonoCardPattern[];
extern const uint8_t ColorCardPattern[];
extern const uint8_t SpritePattern[];


void InitVram() 
{
    InitializeColors(PaletteValues);
    
    auto c = MakeTileMono(Char_Ascii, ::AsciiPattern, 64, 7);
    c = MakeTileMono(c, MonoPattern, ColorElements);
    c = MakeTileColor(c, ColorPattern, Char_Card - Char_Color);
    c = MakeTileColor(c, ColorCardPattern, 4);
    c = MakeTileMono(c, MonoCardPattern, 4 * 13, 7);

    memcpy(::SpritePattern, neuras::SpritePattern, SpritePatternSize * Pattern_End);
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


void Erase2XY(byte x, byte y)
{
    Erase2(VramPtr(x, y));
}

}
