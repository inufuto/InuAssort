#include "Map.h"
#include "CopyMemory.h"
#include "Main.h"
#include "Stages.h"
#include "Man.h"
#include "Knife.h"
#include "Monster.h"
#include "Vram.h"
#include "Chars.h"

namespace mazy {

byte StageWidth, StageHeight;
byte MapWidth, MapHeight;
byte Map[MapSize];
byte BaseX, BaseY;
byte GoalX, GoalY;
constptr<byte> pStage;

static byte maskBit, mapByte;
static ptr<byte> pMap;

byte ToMapSize(byte a)
{
    return (a << 1) + a + 1;
}

static void RotBit()
{
    maskBit <<= 1;
    if (maskBit == 0) {
        pMap[0] = mapByte;
        ++pMap;
        mapByte = 0;
        maskBit = 1;
    }
}

static void RotBit2()
{
    maskBit <<= 1;
    if (maskBit == 0) {
        pMap[0] = mapByte;
        pMap[MapStep] = mapByte;
        ++pMap;
        mapByte = 0;
        maskBit = 1;
    }
}


void _deb(){}
void InitMap()
{
    ptr<byte> pMapRow;
    byte xCount, yCount, sourceByte, bitCount;

    FillMemory(Map, MapSize, 0);
    {
        byte count;
        TimeRate = 10;
        count = CurrentStage;
        while (count > StageCount) {
            --TimeRate;
            count -= StageCount;
        }
    }
    pStage = Stages[CurrentStage & 0x0f];
    StageWidth = *pStage; 
    MapWidth = ToMapSize(StageWidth);
    ++pStage;
    StageHeight = *pStage; 
    MapHeight = ToMapSize(StageHeight);
    ++pStage;

    pMapRow = Map;

    pMap = pMapRow;
    maskBit = 1;
    mapByte = 0;
    xCount = MapWidth;
    do {
        mapByte |= maskBit;
        RotBit();
        --xCount;
    } while (xCount != 0);
    *pMap = mapByte;
    pMapRow += MapStep;

    sourceByte = *pStage; ; ++pStage;
    bitCount = 8;
    yCount = StageHeight;
    do {
        pMap = pMapRow;
        maskBit = 1;
        mapByte = 1;
        RotBit2();
        xCount = StageWidth;
        do {
            RotBit2();
            RotBit2();
            if ((sourceByte & 1) != 0) {
                mapByte |= maskBit;
            }
            RotBit2();
            sourceByte >>= 1;
            --bitCount;
            if (bitCount == 0) {
                sourceByte = *pStage; ; ++pStage;
                bitCount = 8;
            }
            --xCount;
        } while (xCount != 0);
        pMap[0] = mapByte;
        pMap[MapStep] = mapByte;
        pMapRow += MapStep * 2;

        pMap = pMapRow;
        maskBit = 1;
        mapByte = 1;
        RotBit();
        xCount = StageWidth;
        do {
            if ((sourceByte & 1) != 0) {
                mapByte |= maskBit;
                RotBit();
                mapByte |= maskBit;
                RotBit();
            }
            else {
                RotBit();
                RotBit();
            }
            mapByte |= maskBit;
            RotBit();
            sourceByte >>= 1;
            --bitCount;
            if (bitCount == 0) {
                sourceByte = *pStage; ; ++pStage;
                bitCount = 8;
            }
            --xCount;
        } while (xCount != 0);
        *pMap = mapByte;
        
        pMapRow += MapStep;
        --yCount;
    } while (yCount != 0);
    if (bitCount == 8) {
        --pStage;
    }

    InitMan();
    GoalX = ToMapSize(*pStage); ++pStage;
    GoalY = ToMapSize(*pStage); ++pStage;
    InitKnives();
    InitMonsters();
    StageTime = pStage[0] + (((word)pStage[1]) << 8);
    // {
    //     byte b;
    //     b = pStage[1];
    //     StageTime = pStage[0] + (((word)b) << 8);
    // }
}


void DrawGoal()
{
    static bool blink;
    if (blink) {
        VPut2(GoalX, GoalY, Char_Goal);
        blink = false;
    }
    else {
        blink = true;
    }
}


static ptr<byte> MapPtr(byte x, byte y)
{
    return Map + (((word)y) << 3) + (x >> 3);
}


bool CanMove1(byte x, byte y)
{
    ptr<byte> pMap;
    byte bit;
    pMap = MapPtr(x, y);
    x &= 7;
    bit = 1;
    while (x != 0) {
        bit <<= 1;
        --x;
    }
    return (pMap[0] & bit) == 0;
}


bool CanMove2(byte x, byte y)
{
    ptr<byte> pMap;
    word bit;
    byte l, h;
    pMap = MapPtr(x, y);
    x &= 7;
    bit = 3;
    while (x != 0) {
        bit <<= 1;
        --x;
    }
    l = bit;
    h = bit >> 8;
    return 
        (pMap[0] & l) == 0 &&
        (pMap[1] & h) == 0 &&
        (pMap[MapStep + 0] & l) == 0 &&
        (pMap[MapStep + 1] & h) == 0;
}


void VPut1(sbyte x, sbyte y, byte c)
{
    x -= BaseX;
    y -= BaseY;
    if (x < 0) return;
    if (x >= WindowWidth) return;
    if (y < 0) return;
    if (y >= WindowHeight) return;
    pNextPage[VramOffset(x, y)] = c;
}

void VPut2(sbyte x, sbyte y, byte cc)
{
    constexpr byte size = 2;
    byte width, height;
    ptr<byte> pRow;

    x -= BaseX;
    y -= BaseY;

    if (x <= -size) return;
    if (x >= WindowWidth) return;
    if (y <= -size) return;
    if (y >= WindowHeight) return;

    width = size;
    if (x >= WindowWidth - size) {
        width = WindowWidth - x;
    }
    else if (x < 0) {
        width += x;
        cc -= x;
        x = 0;
    }

    height = size;
    if (y >= WindowHeight - size) {
        height = WindowHeight - y;
    }
    else while (y < 0) {
        --height;
        ++y;
        cc += size;
    }

    pRow = pNextPage + VramOffset(x, y);

    do {
        ptr<byte> p;
        byte count, xc;
        p = pRow;
        count = width;
        xc = cc;
        do {
            *p = xc;
            ++p;
            ++xc;
            --count;
        } while (count != 0);
        pRow += VramRowSize;
        cc += size;
        --height;
    } while (height != 0);
}


void MapToVram()
{
    auto pVram = pNextPage;
    auto pMap0 = Map + (BaseY << 3) + (BaseX >> 3);
    auto bit0 = 1 << (BaseX & 7);
    for (auto y = 0; y < WindowHeight; ++y) {
        auto pMap1 = pMap0;
        auto bit1 = bit0;
        for (auto x = 0; x < WindowWidth; ++x) {
            auto c = (*pMap1 & bit1) != 0 ? Char_Wall : Char_Space;
            *pVram++ = c;
            bit1 <<= 1;
            if ((bit1 & 0xff) == 0) {
                ++pMap1;
                bit1 = 1;
            }
        }
        pVram += VramRowSize - WindowWidth * VramStep;
        pMap0 += MapStep;
    }
}

}