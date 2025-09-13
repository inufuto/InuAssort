#include "Vram.h"
#include "Ntsc.h"

void MakeTileMono(byte c, const byte* pSource, byte count, byte color)
{
    auto pDestination = TilePattern + TilePatternSize * c;
    while (count-- > 0) {
        for (auto y0 = 0; y0 < TileHeight; y0 += 2) {
            auto source = *pSource++;
            byte bit = 0x80;
            for (auto y1 = 0; y1 < 2; ++y1) {
                for (auto x0 = 0; x0 < TileWidth; x0 += 2) {
                    byte destination = 0;
                    for (auto x1 = 0; x1 < 2; ++x1) {
                        destination <<=4;
                        if ((source & bit) != 0) {
                            destination |= color;
                        }
                        bit >>= 1;
                    }
                    *pDestination++ = destination;
                }
            }
        }
    }
}

void ClearScreen() 
{
    for (auto pVram = Vram; pVram < Vram + VramWidth * VramHeight; ++pVram) {
        *pVram = 0;
    }
}

ptr<byte> PrintS(ptr<byte> pVram, constptr<char> p)
{
    byte c;
    while ((c = *p) != 0) {
        pVram = PrintC(pVram, c);
        ++p;
    }
    return pVram;
}

void Put2C(ptr<byte> pVram, byte c)
{
    for (auto i = 0; i < 2; ++i) {
        for (auto j = 0; j < 2; ++j) {
            pVram = Put(pVram, c);
            ++c;
        }
        pVram += VramWidth - 2 * VramStep;
    }
}
