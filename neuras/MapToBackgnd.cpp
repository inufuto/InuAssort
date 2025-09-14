#include "MapToBackgnd.h"
#include "Vram.h"
#include "Stage.h"
#include "Chars.h"

namespace neuras {

constexpr byte Wall_Left = 0x01;
constexpr byte Wall_Right = 0x02;
constexpr byte Wall_Top = 0x04;
constexpr byte Wall_Bottom = 0x08;

void MapToBackgnd() {
    ClearScreen();
    {
        auto pVram = Vram + VramRowSize;
        auto pMap = WallMap;
        byte b = *pMap;
        ++pMap;
        byte bit = 1;
        for (auto i = 0;  i < StageHeight; ++i) {
            for (auto j = 0; j < StageWidth; ++j) {
                byte c = (b & bit) != 0 ? Char_Wall | 0x0f : Char_Wall;
                pVram = Put(pVram, c);
                if ((bit <<= 1) == 0) {
                    b = *pMap;
                    ++pMap;
                    bit = 1;
                }
            }
            pVram += VramRowSize - StageWidth * VramStep;
        }
    } 
    {
        auto pVram = Vram + VramRowSize;
        for (auto y = 0; y < StageHeight; ++y) {
            for (auto x = 0; x < StageWidth; ++x) {
                byte c, old;
                old = ReadVram(pVram);
                c = old;
                if (x > 0 && ReadVram(pVram - 1 * VramStep) != Char_Wall) {
                    c &= ~Wall_Left;
                }
                if (ReadVram(pVram + 1 * VramStep) != Char_Wall) {
                    c &= ~Wall_Right;
                }
                if (y > 0 && ReadVram(pVram - VramRowSize) != Char_Wall) {
                    c &= ~Wall_Top;
                }
                if (y < StageHeight-1 && ReadVram(pVram + VramRowSize) != Char_Wall) {
                    c &= ~Wall_Bottom;
                }
                if (c == Char_Wall && old != Char_Wall) {
                    c = 0x10;
                }
                pVram = Put(pVram, c);
            }
            pVram += VramRowSize - StageWidth * VramStep;
        }
    }
    {
        auto pVram = Vram + VramRowSize;
        for (auto  y = 0; y < StageHeight; ++y) {
            for (auto x = 0; x < StageWidth; ++x) {
                if (ReadVram(pVram) == 0x10) {
                    Put(pVram, Char_Wall);
                }
                pVram += VramStep;
            }
            pVram += VramRowSize - StageWidth * VramStep;
        }
    }
}

}