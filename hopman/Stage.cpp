#include "Stage.h"
#include "Stages.h"
#include "Main.h"
#include "Vram.h"
#include "Sprite.h"
#include "Status.h"
#include "CopyMemory.h"
#include "Man.h"
#include "Goal.h"
#include "Lift.h"
#include "Monster.h"
#include "Chars.h"

namespace hopman {

constptr<Stage> pStage;
constptr<byte> pStageBytes;
byte CellMap[ColumnCount / ColumnsPerByte * FloorCount];
byte LeftX, DotOffset;
bool Cleared;
bool BackgroundChanged;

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
}


void InitTrying()
{
    {
        byte i;
        StageTime = 25;
        i = pStage->itemCount;
        do {
            StageTime += 10;
            --i;
        } while (i != 0);
    }
    ItemCount = pStage->itemCount;
    HideAllSprites();
    ClearScreen();
    PrintStatus();

    CopyMemory(CellMap, pStageBytes, ColumnCount / ColumnsPerByte * FloorCount);
    LeftX = 0;
    DotOffset = 0;
    Cleared = false;
    InitMan();
    InitGoal();
    InitLifts();
    InitMonsters();
    ShowLifts();
    ShowMonsters();
    BackgroundChanged = true;
    DrawAll();
}


void Scroll()
{
    byte newLeft, newOffset;

    newOffset = Man._.xd;// & 0xfe;
    if (Man._.x < WindowWidth / 2 - 1) {
        newLeft = 0;
        newOffset = 0;
    }
    else {
        newLeft = Man._.x - (WindowWidth / 2 - 1);
        if (newLeft >= StageWidth - WindowWidth) {
            newLeft = StageWidth - WindowWidth;
            newOffset = 0;
        }
    }
    if (newLeft != LeftX) {
        LeftX = newLeft;
        DotOffset = newOffset;
    }
    else if (newOffset != DotOffset) {
        DotOffset = newOffset;
    }
    BackgroundChanged = true;
    ShowGoal();
    ShowLifts();
    ShowMonsters();
}


byte GetCell(byte column, byte floor)
{
    ptr<byte> pCell;
    if (floor >= FloorCount) return Cell_Space;
    pCell = CellMapPtr(column, floor);
    column <<= 1;
    return (*pCell >> (column & 6)) & Cell_Mask;
}


void SetCell(byte column, byte floor, byte cell)
{
    ptr<byte> pCell;
    byte shift, b;
    pCell = CellMapPtr(column, floor);
    b = *pCell;
    shift = (column << 1) & 6;
    b &= ~(0x03 << shift);
    b |= (cell << shift);
    *pCell = b;
}


byte XToColumn(byte x)
{
    return x >> ColumnShift;
}


byte YToFloor(byte y)
{
    y >>= CoordShift;
    if (y < StageTop) return 0;
    return (y - StageTop) >> FloorShift;
}


byte FloorToY(byte floor)
{
    return (floor << FloorShift) + StageTop;
}


byte ColumnToX(byte column)
{
    return column << ColumnShift;
}

void MapToVram()
{
	static const uint8_t CellChars[] = {
		// shift0
		// 0
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 1
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 2
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight0, Char_Item_TopRight_Space0,
		Char_Item_BottomLeft_Item_BottomRight0, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 3
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle0, Char_Needle_Needle0,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 4
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 5
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 6
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight0, Char_Item_TopRight_Space0,
		Char_Item_BottomLeft_Item_BottomRight0, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 7
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle0, Char_Needle_Needle0,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 8
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 9
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 10
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight0, Char_Item_TopRight_Space0,
		Char_Item_BottomLeft_Item_BottomRight0, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 11
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle0, Char_Needle_Needle0,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 12
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 13
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 14
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight0, Char_Item_TopRight_Space0,
		Char_Item_BottomLeft_Item_BottomRight0, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 15
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle0, Char_Needle_Needle0,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// shift1
		// 0
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 1
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Space1,
		// 2
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight1, Char_Item_TopRight_Space1,
		Char_Item_BottomLeft_Item_BottomRight1, Char_Space,
		Char_Floor_Floor0, Char_Floor_Space1,
		// 3
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle1, Char_Needle_Space1,
		Char_Floor_Floor0, Char_Floor_Space1,
		// 4
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Floor1,
		// 5
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 6
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight1, Char_Item_TopRight_Space1,
		Char_Item_BottomLeft_Item_BottomRight1, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 7
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle1, Char_Needle_Space1,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 8
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Floor1,
		// 9
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 10
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight1, Char_Item_TopRight_Space1,
		Char_Item_BottomLeft_Item_BottomRight1, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 11
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle1, Char_Needle_Space1,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 12
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Needle1,
		Char_Space, Char_Space_Floor1,
		// 13
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Needle1,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 14
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight1, Char_Item_TopRight_Space1,
		Char_Item_BottomLeft_Item_BottomRight1, Char_Space_Needle1,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 15
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle1, Char_Needle_Needle1,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// shift2
		// 0
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 1
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Space2,
		// 2
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight2, Char_Item_TopRight_Space2,
		Char_Item_BottomLeft_Item_BottomRight2, Char_Space,
		Char_Floor_Floor0, Char_Floor_Space2,
		// 3
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle2, Char_Needle_Space2,
		Char_Floor_Floor0, Char_Floor_Space2,
		// 4
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Floor2,
		// 5
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 6
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight2, Char_Item_TopRight_Space2,
		Char_Item_BottomLeft_Item_BottomRight2, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 7
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle2, Char_Needle_Space2,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 8
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Item_BottomLeft2,
		Char_Space, Char_Space_Floor2,
		// 9
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Item_BottomLeft2,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 10
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight2, Char_Item_TopRight_Space2,
		Char_Item_BottomLeft_Item_BottomRight2, Char_Space_Item_BottomLeft2,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 11
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle2, Char_Needle_Item_BottomLeft2,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 12
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Needle2,
		Char_Space, Char_Space_Floor2,
		// 13
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Needle2,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 14
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight2, Char_Item_TopRight_Space2,
		Char_Item_BottomLeft_Item_BottomRight2, Char_Space_Needle2,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 15
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle2, Char_Needle_Needle2,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// shift3
		// 0
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 1
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Space3,
		// 2
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight3, Char_Space,
		Char_Item_BottomLeft_Item_BottomRight3, Char_Space,
		Char_Floor_Floor0, Char_Floor_Space3,
		// 3
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle3, Char_Space,
		Char_Floor_Floor0, Char_Floor_Space3,
		// 4
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space_Floor3,
		// 5
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 6
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight3, Char_Space,
		Char_Item_BottomLeft_Item_BottomRight3, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 7
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle3, Char_Space,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 8
		Char_Space, Char_Space,
		Char_Space, Char_Space_Item_TopLeft3,
		Char_Space, Char_Space_Item_BottomLeft3,
		Char_Space, Char_Space_Floor3,
		// 9
		Char_Space, Char_Space,
		Char_Space, Char_Space_Item_TopLeft3,
		Char_Space, Char_Space_Item_BottomLeft3,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 10
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight3, Char_Space_Item_TopLeft3,
		Char_Item_BottomLeft_Item_BottomRight3, Char_Space_Item_BottomLeft3,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 11
		Char_Space, Char_Space,
		Char_Space, Char_Space_Item_TopLeft3,
		Char_Needle_Needle3, Char_Space_Item_BottomLeft3,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 12
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Needle_Needle3,
		Char_Space, Char_Space_Floor3,
		// 13
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Space, Char_Needle_Needle3,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 14
		Char_Space, Char_Space,
		Char_Item_TopLeft_Item_TopRight3, Char_Space,
		Char_Item_BottomLeft_Item_BottomRight3, Char_Needle_Needle3,
		Char_Floor_Floor0, Char_Floor_Floor0,
		// 15
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		Char_Needle_Needle3, Char_Needle_Needle3,
		Char_Floor_Floor0, Char_Floor_Floor0,
    };
    
    auto pChars = CellChars + (DotOffset & 0xfe) * 4 * 16;
    auto pVramRow = pNextPage + VramRowSize * WindowTop;
    auto left = 0;
    if ((LeftX & 1) != 0) {
        --left;
        pVramRow -= VramStep;
    }
    auto leftColumn = LeftX >> 1;
    auto pCellRow = CellMap + (leftColumn >> 2);
    for (auto floor = 0; floor < FloorCount; ++floor) {
        auto x = left;
        auto pVram = pVramRow;
        auto column = leftColumn;
        auto pCell = pCellRow;
        uint16_t cell = *pCell++;
        cell = cell | static_cast<byte>(*pCell++) << 8;
        cell >>= (column & 3) << 1;
        while (x < WindowWidth) {
            auto pSource = pChars + ((cell & 0x0f) << 3);
            for (auto i = 0; i < FloorHeight; ++i) {
                for (auto j = 0; j < ColumnWidth; ++j) {
                    if (x >=0 && x < WindowWidth) {
                        *pVram = *pSource;
                    }
                    pVram += VramStep;
                    ++pSource;
                    ++x;
                }
                pVram += VramRowSize - ColumnWidth * VramStep;
                x -= ColumnWidth;
            }
            pVram += ColumnWidth * VramStep - VramRowSize * FloorHeight;
            x += ColumnWidth;
            cell >>= 2;
            if ((++column & 3) == 0) {
                cell = cell | *pCell++ << 8;
            }
        }
        pVramRow += VramRowSize * FloorHeight;
        pCellRow += ColumnCount / ColumnsPerByte;
    }
}

}