#include "Point.h"
#include "Sprite.h"
#include "Main.h"
#include "Chars.h"
#include "Vram.h"

namespace cavit {

constexpr byte MaxCount = Sprite_End - Sprite_Point;
constexpr byte Time = 6;
static const word Values[] = { 10, 20, 40, 80 };

Movable Points[MaxCount];


void InitPoints()
{
    byte sprite;
    sprite = Sprite_Point;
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
        if ((pPoint->status & Movable_Status_Live) != 0) continue;
        pPoint->status |= Movable_Status_Live;
        pPoint->x = x;
        pPoint->y = y;
        pPoint->dx = Time << CoordShift;
        ShowSprite(pPoint->sprite, pPoint->x, pPoint->y, Pattern_Point + rate);
        // DrawAll();
        return;
    }
}


void UpdatePoints()
{
    for (auto& point: Points) {
        ptr<Movable> pPoint = &point;
        if ((pPoint->status & Movable_Status_Live) == 0) continue;
        if (pPoint->dx == 0) {
            pPoint->status = 0;
            HideSprite(pPoint->sprite);
        }
        else {
            --pPoint->dx;
        }
    }
}

}