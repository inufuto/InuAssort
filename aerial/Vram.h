#pragma once
#include "../Ntsc.h"

namespace aerial {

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
extern void DrawAll();
extern ptr<byte> Put2C(ptr<byte> pVram, byte c);
extern ptr<byte> Erase2(ptr<byte> pVram);

}