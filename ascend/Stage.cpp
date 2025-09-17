#include "Vram.h"
#include "Stage.h"
#include "Stages.h"
#include "Main.h"
#include "Chars.h"
#include "Status.h"
#include "Movable.h"
#include "Actor.h"
#include "Man.h"
#include "Sprite.h"
#include "Stage.h"
#include "Fire.h"
#include "Monster.h"
#include "Block.h"
#include "Math.h"

namespace ascend {

constexpr byte VisibleFloorCount = (WindowHeight + FloorHeight - 1) / FloorHeight + 1;
constexpr byte MapWidth = ColumnCount / 4;

constptr<Stage> pStage;
byte StageMap[MapWidth * MaxMapHeight];
static byte timeRate;

byte topY, topRow, yMod, topYRange;
byte dotOffset;

void InitStage() 
{
    {
        constptr<Stage> p;
        byte i, j;
        p = Stages;
        i = 0;
        j = 0;
        timeRate = 10;
        while (i < CurrentStage) {
            ++p;
            ++i;
            ++j;
            if (j >= StageCount) {
                p = Stages;
                j = 0;
                if (timeRate != 0) {
                    --timeRate;
                }
            }
        }
        pStage = p;
    }
    {
        ptr<byte> pSource;
        byte yCount, xCount, b, d, spaceCount, shiftCount;
        yCount = pStage->height;
        auto pBytes = pStage->pBytes;
        pSource = StageMap;
        d = 0;
        shiftCount = 0;
        xCount = ColumnCount;
        do {
            b = *pBytes; ++pBytes;
            spaceCount = b >> 2;
            while (spaceCount != 0) {
                d >>= 2;
                ++shiftCount;
                if (shiftCount >= 4) {
                    *pSource = d; ++pSource;
                    d = 0;
                    shiftCount = 0;
                }
                --spaceCount;
                --xCount;
            }
            d >>= 2;
            d |= (b & CellType_Mask) << 6;
            ++shiftCount;
            if (shiftCount >= 4) {
                *pSource = d; ++pSource;
                d = 0;
                shiftCount = 0;
            }
            --xCount;
            if (xCount == 0) {
                --yCount;
                xCount = ColumnCount;
            }
        } while (yCount != 0);
    }
}


void InitTrying()
{
    byte i;
    StageTime = 100;
    i = pStage->height;
    do {
        StageTime += timeRate;
        --i;
    } while (i != 0);

    HideAllSprites();
    ClearScreen();
    PrintStatus();
    topY = (pStage->height << 2) + FloorHeight - WindowHeight;
    topYRange = topY + 1;
    topRow = 0x80;
    dotOffset = 0;
    RndIndex = 0;
    InitBlocks();
    InitMan();
    InitFires();
    InitMonsters();

    DrawBackground();
    BackgroundChanged = true;
    DrawAll();
}


void DrawBackground()
{
    byte newTopRow;
    yMod = topY;
    newTopRow = -1;
    while (yMod >= FloorHeight) {
        ++newTopRow;
        yMod -= FloorHeight;
    }
    if (newTopRow != topRow) {
        topRow = newTopRow;
    }
    BackgroundChanged = true;
}


byte GetCellType(byte x, byte y)
{
    byte row, offset, b;
    row = (y >> FloorShift) - 1;
    if (row >= pStage->height) return 0;
    x >>= 1;
    offset = ((y - FloorHeight) & 0xfc) + (x >> 2);
    b = StageMap[offset];
    x &= 0x03;
    while (x != 0) {
        b >>= 2;
        --x;
    }
    return b & CellType_Mask;
}


bool IsOnFloor(byte y)
{
    return ((y - Overhead) & FloorMask) == 0;
}


bool IsWall(byte x, byte y)
{
    if ((x & 1) != 0) return false;
    return GetCellType(x, y) == CellType_Wall;
}


byte ToX(byte b)
{
    return (b & 0x0f) << 1;
}


byte ToY(byte b)
{
    byte y;
    y = (b & 0xf0) >> 2;
    return y + (Overhead + FloorHeight);
}


static void Repeat(constptr<byte> pChars, int count, byte& yPos, ptr<byte>& pVram) 
{
	while (count-- > 0) {
		if (yPos < WindowHeight) {
			pVram[0] = *pChars++;
			pVram[1] = *pChars++;
		}
		else {
			pChars += 2;
		}
		pVram += VramRowSize;
		++yPos;
	}
}
void MapToVram()
{
	static const byte Space4[] = {
		// 0
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 1
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 2
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 3
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 4
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 5
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 6
		Char_Space, Char_Space,
		Char_Space, Char_Space,
		// 7
		Char_Space, Char_Space,
		Char_Space, Char_Space,
	};
	static const byte Space2[] = {
		// 0
		Char_Space, Char_Space,
		// 1
		Char_Space, Char_Space,
		// 2
		Char_Space, Char_Space,
		// 3
		Char_Space, Char_Space,
		// 4
		Char_Space, Char_Space,
		// 5
		Char_Space, Char_Space,
		// 6
		Char_Space, Char_Space,
		// 7
		Char_Space, Char_Space,
	};
	static const byte Floor[] = {
		// 0
		Char_Space_Floor0, Char_Space_Floor0,
		// 1
		Char_Space_Floor1, Char_Space_Floor1,
		// 2
		Char_Space_Floor2, Char_Space_Floor2,
		// 3
		Char_Space_Floor3, Char_Space_Floor3,
		// 4
		Char_Space_Floor4, Char_Space_Floor4,
		// 5
		Char_Space_Floor5, Char_Space_Floor5,
		// 6
		Char_Space_Floor6, Char_Space_Floor6,
		// 7
		Char_Space_Floor7, Char_Space_Floor7,
	};
	static const byte SpaceUnderFloor[] = {
		// 0
		Char_Space, Char_Space,
		// 1
		Char_Space, Char_Space,
		// 2
		Char_Space, Char_Space,
		// 3
		Char_Space, Char_Space,
		// 4
		Char_Space, Char_Space,
		// 5
		Char_Floor_Space5, Char_Floor_Space5,
		// 6
		Char_Floor_Space6, Char_Floor_Space6,
		// 7
		Char_Floor_Space7, Char_Floor_Space7,
	};
	static const byte WallUnderFloor[] = {
		// 0
		Char_Wall_Wall0, Char_Space,
		// 1
		Char_Wall_Wall0, Char_Space,
		// 2
		Char_Wall_Wall0, Char_Space,
		// 3
		Char_Wall_Wall0, Char_Space,
		// 4
		Char_Wall_Wall0, Char_Space,
		// 5
		Char_Wall_Wall0, Char_Floor_Space5,
		// 6
		Char_Wall_Wall0, Char_Floor_Space6,
		// 7
		Char_Wall_Wall0, Char_Floor_Space7,
	};
	static const byte SpaceLadder[] = {
		// 0
		Char_Space, Char_Space,
		Char_Space_LeftLadder0, Char_Space_RightLadder0,
		// 1
		Char_Space, Char_Space,
		Char_Space_LeftLadder1, Char_Space_RightLadder1,
		// 2
		Char_Space, Char_Space,
		Char_Space_LeftLadder2, Char_Space_RightLadder2,
		// 3
		Char_Space, Char_Space,
		Char_Space_LeftLadder3, Char_Space_RightLadder3,
		// 4
		Char_Space, Char_Space,
		Char_Space_LeftLadder4, Char_Space_RightLadder4,
		// 5
		Char_Space, Char_Space,
		Char_Space_LeftLadder5, Char_Space_RightLadder5,
		// 6
		Char_Space, Char_Space,
		Char_Space_LeftLadder6, Char_Space_RightLadder6,
		// 7
		Char_Space, Char_Space,
		Char_Space_LeftLadder7, Char_Space_RightLadder7,
	};
	static const byte Ladder4[] = {
		// 0
		Char_Space_LeftLadder0, Char_Space_RightLadder0,
		Char_Space_LeftLadder0, Char_Space_RightLadder0,
		// 1
		Char_LeftLadder_LeftLadder1, Char_RightLadder_RightLadder1,
		Char_LeftLadder_LeftLadder1, Char_RightLadder_RightLadder1,
		// 2
		Char_LeftLadder_LeftLadder2, Char_RightLadder_RightLadder2,
		Char_LeftLadder_LeftLadder2, Char_RightLadder_RightLadder2,
		// 3
		Char_LeftLadder_LeftLadder3, Char_RightLadder_RightLadder3,
		Char_LeftLadder_LeftLadder3, Char_RightLadder_RightLadder3,
		// 4
		Char_Space_LeftLadder0, Char_Space_RightLadder0,
		Char_Space_LeftLadder0, Char_Space_RightLadder0,
		// 5
		Char_LeftLadder_LeftLadder1, Char_RightLadder_RightLadder1,
		Char_LeftLadder_LeftLadder1, Char_RightLadder_RightLadder1,
		// 6
		Char_LeftLadder_LeftLadder2, Char_RightLadder_RightLadder2,
		Char_LeftLadder_LeftLadder2, Char_RightLadder_RightLadder2,
		// 7
		Char_LeftLadder_LeftLadder3, Char_RightLadder_RightLadder3,
		Char_LeftLadder_LeftLadder3, Char_RightLadder_RightLadder3,
	};
	static const byte Ladder2[] = {
		// 0
		Char_Space_LeftLadder0, Char_Space_RightLadder0,
		// 1
		Char_LeftLadder_LeftLadder1, Char_RightLadder_RightLadder1,
		// 2
		Char_LeftLadder_LeftLadder2, Char_RightLadder_RightLadder2,
		// 3
		Char_LeftLadder_LeftLadder3, Char_RightLadder_RightLadder3,
		// 4
		Char_Space_LeftLadder0, Char_Space_RightLadder0,
		// 5
		Char_LeftLadder_LeftLadder1, Char_RightLadder_RightLadder1,
		// 6
		Char_LeftLadder_LeftLadder2, Char_RightLadder_RightLadder2,
		// 7
		Char_LeftLadder_LeftLadder3, Char_RightLadder_RightLadder3,
	};
	static const byte LadderFloor[] = {
		// 0
		Char_Space_Floor0, Char_Space_Floor0,
		// 1
		Char_LeftLadder_Floor1, Char_RightLadder_Floor1,
		// 2
		Char_LeftLadder_Floor2, Char_RightLadder_Floor2,
		// 3
		Char_LeftLadder_Floor3, Char_RightLadder_Floor3,
		// 4
		Char_LeftLadder_Floor4, Char_RightLadder_Floor4,
		// 5
		Char_LeftLadder_Floor5, Char_RightLadder_Floor5,
		// 6
		Char_LeftLadder_Floor6, Char_RightLadder_Floor6,
		// 7
		Char_LeftLadder_Floor7, Char_RightLadder_Floor7,
	};
	static const byte LadderWall[] = {
		// 0
		Char_Wall_Wall0, Char_Space_Floor0,
		// 1
		Char_LeftLadder_Wall1, Char_RightLadder_Floor1,
		// 2
		Char_LeftLadder_Wall2, Char_RightLadder_Floor2,
		// 3
		Char_LeftLadder_Wall3, Char_RightLadder_Floor3,
		// 4
		Char_LeftLadder_Floor4, Char_RightLadder_Floor4,
		// 5
		Char_LeftLadder_Floor5, Char_RightLadder_Floor5,
		// 6
		Char_LeftLadder_Floor6, Char_RightLadder_Floor6,
		// 7
		Char_LeftLadder_Floor7, Char_RightLadder_Floor7,
	};
	static const byte Wall[] = {
		// 0
		Char_Wall_Wall0, Char_Space,
		Char_Wall_Wall0, Char_Space,
		// 1
		Char_Wall_Wall0, Char_Space,
		Char_Wall_Wall0, Char_Space,
		// 2
		Char_Wall_Wall0, Char_Space,
		Char_Wall_Wall0, Char_Space,
		// 3
		Char_Wall_Wall0, Char_Space,
		Char_Wall_Wall0, Char_Space,
		// 4
		Char_Wall_Wall0, Char_Space,
		Char_Wall_Wall0, Char_Space,
		// 5
		Char_Wall_Wall0, Char_Space,
		Char_Wall_Wall0, Char_Space,
		// 6
		Char_Wall_Wall0, Char_Space,
		Char_Wall_Wall0, Char_Space,
		// 7
		Char_Wall_Wall0, Char_Space,
		Char_Wall_Wall0, Char_Space,
	};
	static const byte SpaceWall[] = {
		// 0
		Char_Wall_Wall0, Char_Space_Floor0,
		// 1
		Char_Space_Wall1, Char_Space_Floor1,
		// 2
		Char_Space_Wall2, Char_Space_Floor2,
		// 3
		Char_Space_Wall3, Char_Space_Floor3,
		// 4
		Char_Space_Floor4, Char_Space_Floor4,
		// 5
		Char_Space_Floor5, Char_Space_Floor5,
		// 6
		Char_Space_Floor6, Char_Space_Floor6,
		// 7
		Char_Space_Floor7, Char_Space_Floor7,
	};
	static const byte WallFloorUnderWall[] = {
		// 0
		Char_Wall_Wall0, Char_Space_Floor0,
		// 1
		Char_Wall_Wall0, Char_Space_Floor1,
		// 2
		Char_Wall_Wall0, Char_Space_Floor2,
		// 3
		Char_Wall_Wall0, Char_Space_Floor3,
		// 4
		Char_Wall_Wall0, Char_Space_Floor4,
		// 5
		Char_Wall_Wall0, Char_Space_Floor5,
		// 6
		Char_Wall_Wall0, Char_Space_Floor6,
		// 7
		Char_Wall_Wall0, Char_Space_Floor7,
	};
	static const byte FloorUnderWall[] = {
		// 0
		Char_Space_Floor0, Char_Space_Floor0,
		// 1
		Char_Wall_Floor1, Char_Space_Floor1,
		// 2
		Char_Wall_Floor2, Char_Space_Floor2,
		// 3
		Char_Wall_Floor3, Char_Space_Floor3,
		// 4
		Char_Wall_Wall0, Char_Space_Floor4,
		// 5
		Char_Wall_Wall0, Char_Space_Floor5,
		// 6
		Char_Wall_Wall0, Char_Space_Floor6,
		// 7
		Char_Wall_Wall0, Char_Space_Floor7,
	};

    word charOffset2 = dotOffset << 1;
    word charOffset4 = charOffset2 << 1;
    auto mapHeight = pStage->height;
    int currentRow = static_cast<sbyte>(topRow);
    constptr<byte> pSource = StageMap - MapWidth + currentRow * MapWidth;
    byte yPos = -yMod;
    ptr<byte> pVram = pNextPage - VramRowSize * yMod;
    for (auto i = 0; i < VisibleFloorCount; ++i) {
        for (auto j = 0; j < MapWidth; ++j) {
			byte upperByte, middleByte, lowerByte;
            if (currentRow >= 0) {
				upperByte = currentRow == 0 ? 0x00 : pSource[0];
				middleByte = pSource[MapWidth];
				lowerByte = currentRow < mapHeight - 1 ? pSource[MapWidth * 2] : 0x00;
			}
			else {
				upperByte = 0xff;
				middleByte = 0x00;
				lowerByte = pSource[MapWidth * 2];
			}
			++pSource;
			for (auto k = 0; k < ColumnsPerByte; ++k) {
				constptr<byte> pUpper, pMiddle, pLower;
				switch (middleByte & 3) {
				case 0:
					switch (upperByte & 3) {
					case CellType_Hole:
						pUpper = Space2;
						break;
					default:
						pUpper = SpaceUnderFloor;
					}
					switch (lowerByte & 3) {
					case CellType_Ladder:
						pMiddle = SpaceLadder;
						pLower = Ladder2;
						break;
					case CellType_Wall:
						pMiddle = Space4;
						pLower = SpaceWall;
						break;
					default:
						pMiddle = Space4;
						pLower = Floor;
					}
					break;
				case CellType_Ladder:
					pUpper = Ladder2;
					pMiddle = Ladder4;
					switch (lowerByte & 3) {
					case CellType_Ladder:
						pLower = Ladder2;
						break;
					case CellType_Wall:
						pLower = LadderWall;
						break;
					default:
						pLower = LadderFloor;
						break;
					}
					break;
				case CellType_Wall:
					pUpper = WallUnderFloor;
					pMiddle = Wall;
					switch (lowerByte & 3) {
					case CellType_Wall:
						pLower = WallFloorUnderWall;
						break;
					default:
						pLower = FloorUnderWall;
					}
					break;
				default:
					switch (upperByte & 3) {
					case CellType_Hole:
						pUpper = Space2;
						break;
					default:
						pUpper = SpaceUnderFloor;
					}
					pMiddle = Space4;
					pLower = Space2;
					break;
				}
				Repeat(pUpper + charOffset2, 1, yPos, pVram);
				Repeat(pMiddle + charOffset4, 2, yPos, pVram);
				Repeat(pLower + charOffset2, 1, yPos, pVram);
				pVram += ColumnWidth * VramStep - VramRowSize * FloorHeight;
				yPos -= FloorHeight;
				upperByte >>= 2;
				middleByte >>= 2;
				lowerByte >>= 2;
			}
        }
		pVram += VramRowSize * FloorHeight - (ColumnWidth * ColumnCount) * VramStep;
		++currentRow;
		yPos += FloorHeight;
    }
}

}