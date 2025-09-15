#include "Stage.h"
#include "Stages.h"
#include "Main.h"
#include "Sprite.h"
#include "Vram.h"
#include "Status.h"
#include "Man.h"
#include "Chars.h"
#include "Car.h"
#include "Monster.h"
#include "Item.h"
#include "Point.h"

namespace yewdow {

constexpr auto VramTop = Vram + VramRowSize * StageTop;
constptr<Stage> pStage;
byte CellMap[MapWidth / MapWidthPerByte * MapHeight];
static byte MaxTime;

void InitStage()
{
    constptr<Stage> p;
    byte i, j;
    MaxTime = 60;
    p = Stages;
    i = 0;
    j = 0;
    while (i < CurrentStage) {
        ++p;
        ++i;
        ++j;
        if (j >= StageCount) {
            p = Stages;
            j = 0;
            if (MaxTime >= 30) {
                MaxTime -= 5;
            }
        }
    }
    pStage = p;
}


static ptr<byte> DrawCell(ptr<byte> pVram, byte b)
{
    if (b == 0) {
        return Erase2(pVram);
    }
    if (b == Cell_Wall) {
        return Put2C(pVram, Char_Wall);
    }
    else if (b == Cell_Rock) {
        return Put2C(pVram, Char_Rock);
    }
    return Erase2(pVram);
}


void InitTrying()
{
    {
        StageTime = MaxTime;
        {
            byte i;
            i = pStage->monsterCount;
            do {
                StageTime += 30;
                --i;
            } while (i != 0);
        }
        {
            byte i;
            i = pStage->carCount;
            do {
                StageTime -= 10;
                --i;
            } while (i != 0);
        }
    }
    HideAllSprites();
    ClearScreen();
    PrintStatus();
    {
        auto pSource = pStage->bytes;
        auto pDestination = CellMap;
        auto pVram = VramTop;
        for (auto i = 0; i < MapHeight; ++i) {
            for (auto j = 0; j < MapWidth / 4; ++j) {
                byte source;
                source = *pSource; ++pSource;
                for (auto k = 0; k < 2; ++k) {
                    byte destination;
                    destination = 0;
                    for (auto l = 0; l < 2; ++l) {
                        byte b;
                        b = source & 3;
                        pVram = DrawCell(pVram, b);
                        destination >>= 4;
                        destination |= b << 4;
                        source >>= 2;
                    }
                    *pDestination = destination; ++pDestination;
                }
            }
            pVram += VramRowSize * 2 - MapWidth * 2 * VramStep;
        }
    }
    // MapToVram();
    InitMan();
    InitCars();
    InitMonsters();
    InitItems();
    InitPoints();
    DrawFence();
    // DrawAll();
}


bool CanMoveTo(byte x, byte y)
{
    byte cell;
    if (x >= MapWidth || y >= MapHeight) return false;
    cell = GetCell(x, y);
    return cell != Cell_Wall && cell != Cell_Rock;
}


void EraseCell(byte x, byte y)
{
    SetCell(x, y, Cell_Space);
    Erase2XY(x << 1, (y << 1) + StageTop);
}

static auto MapPtr(byte x, byte y) {
    return CellMap + (y * 8) + (x >> 1);
}

byte GetCell(byte x, byte y) 
{
    auto b = *MapPtr(x, y);
    if ((x & 1) != 0) {
        b >>= 4;
    }
    return b & 0x0f;
}

void SetCell(byte x, byte y, byte cell)
{
    auto p = MapPtr(x, y);
    if ((x & 1) == 0) {
        *p = (*p & 0xf0) | (cell & 0x0f);
    }
    else {
        *p = (*p & 0x0f) | ((cell << 4) & 0xf0);
    }
}


}