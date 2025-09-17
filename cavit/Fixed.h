#pragma once
#include "../cate.h"

namespace cavit {

constexpr byte Fixed_Status_None = 0x00;
constexpr byte Fixed_Status_Exist = 0x01;

struct Fixed
{
    byte x, y;
    byte sprite;
    byte status;
};

extern byte FixedX(byte b);
extern byte FixedY(byte b);
extern constptr<byte> InitFixeds(ptr<Fixed> pObj, byte sprite, byte maxCount, constptr<byte> pStage);
extern void HitBox();

}