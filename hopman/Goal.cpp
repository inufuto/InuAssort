#include "Goal.h"
#include "Sprite.h"
#include "Chars.h"

namespace hopman {

static Movable Elements[4];

void InitGoal()
{
    byte sprite;
    sprite = Sprite_Goal;
    for (auto& element: Elements) {
        auto pElement = &element;
        pElement->sprite = sprite;
        pElement->xd = 0;
        ++sprite;
    }
    Elements[0].x = GoalX - 1;
    Elements[1].x = GoalX + 1;
    Elements[2].x = GoalX - 1;
    Elements[3].x = GoalX + 1;
    Elements[0].y = GoalY - CoordRate * 2;
    Elements[1].y = GoalY - CoordRate * 2;
    Elements[2].y = GoalY;
    Elements[3].y = GoalY;
}


void ShowGoal()
{
    byte pattern;
    pattern = Pattern_Goal;
    for (auto& element : Elements) {
        auto pElement = &element;
        ShowSprite(pElement, pattern);
        ++pattern;
    }
}

}