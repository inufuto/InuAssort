#pragma once
#include "../Ntsc.h"

namespace mazy {

constexpr byte WindowWidth = 32;
constexpr byte WindowHeight = 24;

extern byte VisiblePage;
extern ptr<byte> pNextPage;

extern void InitVram();
inline word VramOffset(byte x, byte y) {
    return y * VramRowSize + x * VramStep;
}
extern void ClearScreen();
extern ptr<byte> Put(ptr<byte> pVram, byte c);
inline ptr<byte> PrintC(ptr<byte> pVram, byte c)
{
    return Put(pVram, c - 0x20);
}
extern void SwitchPage();
extern ptr<byte> Put2C(ptr<byte> pVram, byte c);

}