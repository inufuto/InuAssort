#include "Movable.h"
#include "Point.h"
#include "Sprite.h"
#include "Main.h"
#include "Chars.h"

namespace yewdow {

constexpr byte Count = 2;
constexpr byte InvalidY = 0xe0;
constexpr byte Time = 6;
static const word Values[] = { 10, 20, 40, 80 };

Point Points[Count];


void InitPoints()
{
    byte sprite;
    sprite = Sprite_Point;
    for (auto pPoint = Points; pPoint < Points + Count; ++pPoint) {
        pPoint->_.y = InvalidY;
        pPoint->_.sprite = sprite;
        HideSprite(sprite);
        ++sprite;
    }
}


void StartPoint(byte x, byte y, byte rate)
{
    if (rate >= 4) rate = 3;
    AddScore(Values[rate]);
    for (auto pPoint = Points; pPoint < Points + Count; ++pPoint) {
        if (pPoint->_.y == InvalidY) {
            pPoint->_.x = x;
            pPoint->_.y = y;
            pPoint->clock = Time << CoordShift;
            ShowSprite(&pPoint->_, Pattern_Point + rate);
            return;
        }
    }
}


void UpdatePoints()
{
    for (auto pPoint = Points; pPoint < Points + Count; ++pPoint) {
        if (pPoint->_.y != InvalidY) {
            if (pPoint->clock == 0) {
                pPoint->_.y = InvalidY;
                HideSprite(pPoint->_.sprite);
            }
            else {
                --pPoint->clock;
            }
        }
    }
}

}