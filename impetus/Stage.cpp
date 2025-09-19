#include "Stage.h"
#include "Stages.h"
#include "Main.h"
#include "Vram.h"
#include "Chars.h"
#include "CopyMemory.h"
#include "Fighter.h"
#include "FighterBullet.h"
#include "SkyEnemy.h"
#include "EnemyBullet.h"
#include "Bang.h"
#include "Math.h"
#include "Status.h"
#include "Barrier.h"
#include "GroundEnemy.h"
#include "Fort.h"
#include "Sprite.h"
#include "Item.h"

namespace impetus {

constexpr byte FortStartY = TileSize; //250;//
constexpr byte GroundWidth = WindowWidth / TileSize;
constexpr byte GroundHeight = (WindowHeight + TileSize * 2 - 1) / TileSize;
constexpr byte ForestChar = Char_Terrain + 3;

static constptr<Stage> pStage;
static constptr<byte> pMap;
static byte skyElementCount;
constptr<SkyElement> pSkyElement;
byte SkyElementBits;
byte groundElementCount;
constptr<GroundElement> pGroundElement;

static byte mapOffset;
int topRow;
byte dotOffset;

byte Ground[GroundWidth * GroundHeight];
sbyte GroundY;


static void FillTiles()
{
    CopyMemory(Ground, pMap, GroundWidth);
}


void InitStage()
{
    byte i, j;
    i = 0;
    j = 0;
    pStage = Stages;
    while (i < CurrentStage) {
        ++pStage;
        ++i;
        ++j;
        if (j >= StageCount) {
            pStage = Stages;
            j = 0;
        }
    }

    mapOffset = pStage->mapOffset;
    skyElementCount = pStage->skyElementCount;
    pSkyElement = pStage->pSkyElements;
    pMap = MapBytes + (MapHeight - 1) * MapWidth + mapOffset;
    topRow = MapHeight * TileSize;
    GroundY = -TileSize;
    groundElementCount = pStage->groundElementCount;
    pGroundElement = pStage->pGroundElement;

    dotOffset = 0;

    FillTiles();
    BackgroundChanged = true;
}

void InitTrying()
{
    SkyElementBits = 0;
    RndIndex = 0;

    HideAllSprites();
    InitFighter();
    InitFighterBullets();
    InitSkyEnemies();
    InitBarriers();
    InitGroundEnemies();
    InitFort();
    InitEnemyBullets();
    InitBangs();
    InitItem();

    FillMemory(Ground + GroundWidth, GroundWidth, 5);
    FillMemory(Ground + GroundWidth * 2, GroundWidth * (GroundHeight - 2), 12);
}


void ScrollGround()
{
    if (FortLife != 0) return;

    ScrollGroundEnemy();
    ++dotOffset;
    if (dotOffset == CoordRate) {
        dotOffset = 0;
        ++GroundY;
        --topRow;
        if (topRow == FortStartY && FortLife == 0) {
            StartFort();
        }        
        if (topRow == 0) {
            RollDown();
            ++CurrentStage;
            InitStage();
            PrintStage();
        }
        else if ((topRow & 3) == 0) {
            pMap -= MapWidth;
            RollDown();
            FillTiles();
            GroundY = -TileSize;
        }
        if (skyElementCount > 0 && pSkyElement->row >= topRow) {
            SkyElementBits = pSkyElement->bits;
            ++pSkyElement;
            --skyElementCount;
        }
        StartSkyEnemy();
        StartGroundEnemy();
    }
    BackgroundChanged = true;
}

void DrawGround()
{
    auto pVram = pNextPage + VramRowSize * GroundY;
    auto pGround = Ground;
    auto yPos = GroundY;
    while (yPos < WindowHeight) {
        for (auto column = 0; column < GroundWidth; ++column) {
            auto pChars = Tiles[*pGround++].chars[dotOffset];
            for (auto yi = 0; yi < TileSize; ++yi) {
                if (yPos >=0 && yPos < WindowHeight) {
                    for (auto xi = 0; xi < TileSize; ++xi) {
                        *pVram++ = *pChars++;                    
                    }
                    pVram += VramRowSize - TileSize *VramStep;
                }
                else {
                    pChars += TileSize;
                    pVram += VramRowSize;
                }
                ++yPos;
            }
            pVram += TileSize *VramStep - VramRowSize * TileSize;
            yPos -= TileSize;
        }
        pVram += VramRowSize * TileSize - TileSize * GroundWidth * VramStep;
        yPos += TileSize;
    }
}

void RollDown()
{
    auto pGround = Ground + GroundWidth * (GroundHeight - 1);
    for (auto i = 0; i < GroundWidth * (GroundHeight - 1); ++i) {
        --pGround;
        pGround[GroundWidth] = pGround[0];
    };
}

}