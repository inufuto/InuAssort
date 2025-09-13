#pragma once
#include <cstring>
#include "cate.h"

constexpr auto VramWidth = 40;
constexpr auto VramHeight = 25;
constexpr auto VramStep = 1;
constexpr auto VramRowSize = VramWidth;

extern uint8_t Vram[];

extern void MakeTileMono(byte c, const byte* pSource, byte count, byte color);
extern void ClearScreen();
inline ptr<byte> Put(ptr<byte> pVram, byte c) {
    *pVram++ = c;
    return pVram;
}
inline ptr<byte> VramPtr(byte x, byte y) {
    return Vram + y * VramWidth + x;
}
inline ptr<byte> PrintC(ptr<byte> pVram, byte c) {
    return Put(pVram, c - 0x20);
}
extern ptr<byte> PrintS(ptr<byte> pVram, constptr<char> p);
extern void Put2C(ptr<byte> pVram, byte c);
