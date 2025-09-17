#include "Point.h"
#include "Sprite.h"
#include "Main.h"
#include "Chars.h"

namespace osotos {

constexpr byte MaxTime = 6;
static const word Values[] = { 10, 20, 40, 80 };

Movable Points[Sprite_End - Sprite_Point];


void InitPoints()
{
    byte sprite = Sprite_Point;
    for (auto& point: Points) {
        ptr<Movable> pPoint = &point;
        pPoint->status = 0;
        pPoint->sprite = sprite;
        HideSprite(sprite);
        ++sprite;
    }
}


void StartPoint(byte x, byte y, byte rate)
{
    AddScore(Values[rate]);
    for (auto& point: Points) {
        ptr<Movable> pPoint = &point;
        if ((pPoint->status & Movable_Live) != 0) continue;
        pPoint->status = Movable_Live | MaxTime << CoordShift;
        pPoint->x = x;
        pPoint->y = y;
        ShowSprite(pPoint, Pattern_Point + rate);
        return;
    }
}


void UpdatePoints()
{
    for (auto& point: Points) {
        ptr<Movable> pPoint = &point;
        byte status = pPoint->status;
        if ((status & Movable_Live) == 0) continue;
        byte time = status & ~Movable_Live;
        if (time == 0) {
            pPoint->status = 0;
            HideSprite(pPoint->sprite);
        }
        else {
            --time;
            pPoint->status = Movable_Live | time;
        }
    }
}

}