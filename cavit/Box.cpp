#include "Box.h"
#include "Stage.h"
#include "Stages.h"
#include "Chars.h"
#include "Sprite.h"
#include "Point.h"
#include "Man.h"
#include "Sound.h"

namespace cavit {

Fixed Boxes[MaxBoxCount];
byte BoxCount;

constptr<byte> InitBoxes(constptr<byte> pStage)
{
    return InitFixeds(Boxes, Sprite_Box, MaxBoxCount, pStage);
}


void DrawBoxes()
{
    BoxCount = 0;
    for (auto& box: Boxes) {
        ptr<Fixed> pBox = &box;
        if (pBox->status == 0) continue;
        ShowSprite(pBox->sprite, pBox->x << 3, pBox->y << 3, Pattern_Box);
        *TerrainMapPtr(pBox->x >> 1, pBox->y >> 1) |= Terrain_Soil | Wall_All;
        ++BoxCount;
    }
}


void HitBox()
{
    byte x, y;
    x = man.x >> CoordShift;
    y = man.y >> CoordShift;
    for (auto& box: Boxes) {
        ptr<Fixed> pBox = &box;
        if (pBox->status == 0) continue;
        if (pBox->x == x && pBox->y == y) {
            pBox->status = 0;
            HideSprite(pBox->sprite);
            Sound_Get();
            StartPoint(man.x, man.y, 0);
            --BoxCount;
            return;
        }
    }
}

}