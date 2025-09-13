#pragma once
#include "../Ntsc.h"

namespace antiair {

constexpr byte WindowTop = 1;
constexpr byte WindowWidth = 32;
constexpr byte WindowHeight = 22;

extern byte VisiblePage;
extern ptr<byte> pNextPage;
extern bool BackgroundChanged;

extern void InitVram();
extern void ClearScreen();
extern ptr<byte> Put(ptr<byte> pVram, byte c);
inline ptr<byte> PrintC(ptr<byte> pVram, byte c)
{
    return Put(pVram, c - 0x20);
}

extern void DrawAll();
extern ptr<byte> Put2C(ptr<byte> pVram, byte c);
extern ptr<byte> Erase2(ptr<byte> pVram);

}