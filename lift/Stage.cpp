#include "Stage.h"
#include "Stages.h"
#include "Main.h"
#include "Vram.h"
#include "Movable.h"
#include "Sprite.h"
#include "Chars.h"
#include "Status.h"
#include "Item.h"
#include "Actor.h"
#include "Man.h"
#include "Lift.h"
#include "Monster.h"
#include "Point.h"

namespace lift {

// constexpr byte StageHeight = VramHeight - 2 - 2;

constptr<Stage> pStage;
byte CellMap[ColumnCount * FloorCount];
static byte timeRate;

static void DrawStage()
{
    ptr<byte> pVram;
    byte b, mask;
    pVram = Vram + VramRowSize * (StageTop - 2);

    pVram = Put(pVram, Char_Roof_Left);
    for (auto i = 0; i < StageWidth - 2; ++i) {
        pVram = Put(pVram, Char_Roof_Center);
    }
    pVram = Put(pVram, Char_Roof_Right);
    pVram += VramRowSize - StageWidth * VramStep;
    for (auto i = 0; i < StageWidth; ++i) {
        pVram = Put(pVram, Char_Roof_Center);
    }
    pVram += VramRowSize - StageWidth * VramStep;

    auto pCell = CellMap;
    auto pBits = pStage->floorBits;
    b = *pBits; ++pBits; 
    mask = 1;
    for (auto i = 0; i < FloorCount - 1; ++i) {
        pVram += VramRowSize * (FloorHeight - 1);
        for (auto j = 0; j < ColumnCount; ++j) {
            byte cell;
            if ((b & mask) != 0) {
                cell = Cell_Type_Floor;
                for (auto k = 0; k < ColumnWidth; ++k) {
                    pVram = Put(pVram, Char_Floor);
                }
            }
            else {
                cell = 0;
                pVram += 2 * VramStep;
            }
            *pCell = cell; ++pCell;
            mask <<= 1;
            if (mask == 0) {
                b = *pBits; ++pBits; 
                mask = 1;
            }
        }
        pVram += VramRowSize - StageWidth * VramStep;
    }
    {
        pVram += VramRowSize * (FloorHeight - 1);
        for (auto i = 0; i < ColumnCount; ++i) {
            for (auto j = 0; j < ColumnWidth; ++j) {
                pVram = Put(pVram, Char_Floor);
            }
            *pCell = Cell_Type_Floor; ++pCell;
        }
        pVram += VramRowSize - StageWidth * VramStep;
    }
}


void InitStage() 
{
    {
        byte i, j;
        auto p = Stages;
        i = 0;
        j = 0;
        timeRate = 30;
        while (i < CurrentStage) {
            ++p;
            ++i;
            ++j;
            if (j >= StageCount) {
                p = Stages;
                j = 0;
                if (timeRate != 0) {
                    timeRate -= 10;
                }
            }
        }
        pStage = p;
    }
    InitItems();
}


void InitTrying()
{
    HideAllSprites();
    // UpdateSprites();
    ClearScreen();
    PrintStatus();
    DrawStage();
    InitLifts();
    DrawItems();
    InitMan();
    InitMonsters();
    InitPoints();
    {
        byte i;
        StageTime = 90;
        i = pStage->monsterCount;
        do {
            StageTime += timeRate;
            --i;
        } while (i != 0);
    }
    {
        ptr<byte> pCell, pLeft;
        byte rightBit;
        pCell = CellMap;
        for (auto i = 0; i < FloorCount; ++i) {
            pLeft = pCell;
            rightBit = 0;
            for (auto j = 0; j < ColumnCount; ++j) {
                byte cell;
                cell = *pCell;
                if ((cell & Cell_Type_Floor) != 0) {
                    *pCell |= rightBit;
                }
                else {
                    if ((cell & Cell_Type_LiftBit) != 0) {
                        while (pLeft != pCell) {
                            *pLeft |= Cell_LeftLift;
                            ++pLeft;
                        }
                        rightBit = Cell_RightLift;
                    }
                    else {
                        rightBit = 0;
                    }
                }
                ++pCell;
                if ((cell & Cell_Type_Floor) == 0) {
                    pLeft = pCell;
                }
            }
        }
    }
    PrintTime();
    // DrawAll();
}


byte ToX(byte b)
{
    return (b & 0x0f) << 1;
}


byte ToY(byte b)
{
    return ((b & 0xf0) >> 2) + StageTop;
}


ptr<byte> CellMapPtr(byte x, byte y)
{
    byte offset;
    offset = (((y - StageTop) & 0xfc) << 2) + (x >> 1);
    return CellMap + offset;
}

}