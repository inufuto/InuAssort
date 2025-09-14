#include "Item.h"
#include "Stage.h"
#include "Stages.h"
#include "Vram.h"
#include "Chars.h"
#include "Line.h"
#include "Sound.h"
#include "Movable.h"
#include "Point.h"
#include "Sprite.h"
#include "Main.h"
#include "Increaser.h"
#include "Math.h"

namespace cacorm {

byte ItemCount;
Item Items[MaxItemCount];

void InitItems()
{
    ptr<Item> pItem;
    byte i;

    pItem = Items;
    ItemCount = pStage->itemCount;
    auto pBytes = pStage->pItems;
    i = 0;
    while (i < ItemCount) {
        byte b;
        b = *pBytes;
        ++pBytes;
        pItem->x = ((b >> 3) & 0xfe);
        pItem->y = (b & 15) << 1;
        ++i;
        ++pItem;
    }
    while (i < MaxItemCount) {
        pItem->y = StageHeight;
        ++i;
        ++pItem;
    }
}


void DrawItems()
{
    for (auto pItem = Items; pItem < Items + MaxItemCount; ++pItem) {
        byte x, y;
        x = pItem->x;
        y = pItem->y;
        if (y < StageHeight) {
            Put2CXY(x, y + 1, Char_Item);
            *CellMapPtr(x >> 1, y >> 1) = Cell_Item;
        }
    }
}


void EraseItems()
{
    byte rate;
    rate = 0;
    for (auto pItem = Items; pItem < Items + MaxItemCount; ++pItem) {
        byte x, y;
        x = pItem->x;
        y = pItem->y;
        if (y < StageHeight) {
            if (IsSurrounded(x, y)) {
                StartPoint(x << CoordShift, y << CoordShift, rate);
                if (
                    rate != 0 &&
                    !IsIncreaserVisible() &&
                    RemainCount < 10 && 
                    (Rnd() & 7) == 0
                ) {
                    ShowIncreaser(x << CoordShift, y << CoordShift);
                }
                Erase2XY(x, y + 1);
                *CellMapPtr(x >> 1, y >> 1) = Cell_Space;
                pItem->y = StageHeight;
                --ItemCount;
                if (rate < 3) {
                    ++rate;
                }
                // DrawAll();
                Sound_Hit();
            }
        }
    }
}

}