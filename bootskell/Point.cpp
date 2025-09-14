#include "Point.h"
#include "Sprite.h"
#include "Main.h"
#include "Chars.h"

namespace bootskell {

constexpr byte Count = SpriteCount - Sprite_Point;
constexpr byte Time = 6;
static const word Values[] = { 10, 20, 40, 80 };

Movable Points[Count];


void InitPoints()
{
    byte sprite;
    sprite = Sprite_Point;
    for (auto pPoint = Points; pPoint < Points + Count; ++pPoint) {
        pPoint->status = 0;
        pPoint->sprite = sprite;
        HideSprite(sprite);
        ++sprite;
    }
}


void StartPoint(byte x, byte y, byte rate)
{
    AddScore(Values[rate]);
    for (auto pPoint = Points; pPoint < Points + Count; ++pPoint) {
        if ((pPoint->status & Movable_Live) != 0) continue;
        pPoint->status |= Movable_Live;
        pPoint->x = x;
        pPoint->y = y;
        pPoint->clock = Time << CoordShift;
        ShowSprite(pPoint, Pattern_Point + (rate));
        return;
    }
}


void UpdatePoints()
{
    for (auto pPoint = Points; pPoint < Points + Count; ++pPoint) {
        if ((pPoint->status & Movable_Live) == 0) continue;
        if (pPoint->clock == 0) {
            pPoint->status = 0;
            HideSprite(pPoint->sprite);
        }
        else {
            --pPoint->clock;
        }
    }
}

}