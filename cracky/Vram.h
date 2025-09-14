#pragma once
#include <cstring>
#include "../Ntsc.h"

namespace cracky {

constexpr byte StatusHeight = 0;
constexpr byte StageTop = 0;

extern void InitVram();
inline ptr<byte> VramPtr(byte x, byte y) {
    return Vram + y * VramWidth + x;
}
inline void ClearScreen() 
{
    memset(Vram, 0, VramWidth * VramHeight);
}
inline ptr<byte> Put(ptr<byte> pVram, byte c) {
    *pVram++ = c;
    return pVram;
}
inline ptr<byte> PrintC(ptr<byte> pVram, byte c) {
    return Put(pVram, c - 0x20);
}

extern ptr<byte> Put2C(ptr<byte> pVram, byte c);

}