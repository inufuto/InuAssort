#include "Fighter.h"
#include "Sprite.h"

namespace aerial {

void ShowFighter(ptr<Movable> pFighter, byte pattern) 
{
    ShowSprite(pFighter, pattern);
}

}