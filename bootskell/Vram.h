#include <cstring>
#include "../Ntsc.h"

namespace bootskell {

constexpr byte StageTop = 1;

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
inline extern byte ReadVram(ptr<byte> pVram) {
    return *pVram;
}
extern ptr<byte> Put2C(ptr<byte> pVram, byte c);
extern ptr<byte> Put2S(ptr<byte> pVram, constptr<byte> pChars);
extern void Put2CXY(byte x, byte y, byte c);
extern void Put2SXY(byte x, byte y, constptr<byte> pChars);

}