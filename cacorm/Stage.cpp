#include "Stage.h"
#include "Stages.h"
#include "Main.h"
#include "Vram.h"
#include "Movable.h"
#include "Actor.h"
#include "Sprite.h"
#include "Chars.h"
#include "Status.h"
#include "Man.h"
#include "Item.h"
#include "Monster.h"
#include "Point.h"
#include "Increaser.h"

namespace cacorm {

constptr<Stage> pStage;
constptr<byte> pStageBytes;
byte CellMap[MapWidth * MapHeight];

void InitStage() 
{
    {
        byte i, j;
        auto p = Stages;
        i = 0;
        j = 0;
        while (i < CurrentStage) {
            ++p;
            ++i;
            ++j;
            if (j >= StageCount) {
                p = Stages;
                j = 0;
            }
        }
        pStage = p;
        pStageBytes = pStage->bytes;
    }
    InitItems();
    InitMonsters();
}


void InitTrying()
{
    {
        byte i;
        StageTime = 60;
        i = pStage->enemyCount;
        do {
            StageTime += 30;
            --i;
        } while (i != 0);
    }
    HideAllSprites();
    // UpdateSprites();
    ClearScreen();
    PrintStatus();
    {
        ptr<byte> pVram;
        auto pCell = CellMap;
        auto pByte = pStageBytes;
        pVram = Vram + VramRowSize;
        for (auto i = 0; i <MapHeight; ++i) {
            for (auto j = 0; j < MapWidth / 8; ++j) {
                byte b;
                b = *pByte;
                ++pByte;
                for (auto k = 0; k < 8; ++k) {
                    byte cell;
                    if ((b & 1) != 0) {
                        cell = Cell_Wall;
                        Put2C(pVram, Char_Block);
                    }
                    else {
                        cell = Cell_Space;
                        Erase2(pVram);
                    }
                    *pCell = cell;
                    ++pCell;
                    pVram += 2 * VramStep;
                    b >>= 1;
                }
            }
            pVram += VramRowSize * 2 - StageWidth * VramStep;
        }
    }
    InitMan();
    DrawItems();
    StartMonsters();
    InitPoints();
    InitIncreaser();
    // UpdateSprites();
    DrawFence();
}


ptr<byte> CellMapPtr(byte x, byte y)
{
    return CellMap + ((y << 4) + x);
}


byte GetCell(byte x, byte y)
{
    byte xMod, b;
    if (x >= MapWidth || y >= MapHeight) {
        return Cell_Wall;
    }
    return *CellMapPtr(x, y);
}

}