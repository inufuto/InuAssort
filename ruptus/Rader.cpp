#include "Rader.h"
#include "Vram.h"
#include "Fighter.h"
#include "Chars.h"
#include "Vram.h"
#include "Sprite.h"

namespace ruptus {

constexpr byte RaderTop = 12;
constexpr byte RaderLeft = WindowWidth;

void PrintRader()
{
    byte y;
    y = RaderTop;
    for (auto i = 0; i < 12; ++i) {
        byte x;
        x = RaderLeft;
        for (auto j = 0; j < 8; ++j) {
            PutXY(x, y, Char_Map);
            ++x;
        }
        x -= 8;
        ++y;
    }
}

void DrawFortRader(byte x, byte y, bool visible)
{
    x >>= 4;
    y >>= 4;
    PutXY(RaderLeft + x, RaderTop + y, visible ? Char_Map + 1 : Char_Map);
}


void DrawFighterOnRader()
{
    ShowSprite(
        Sprite_MapPoint,
        8 * RaderLeft - 1 + (FighterX >> 1),
        8 * RaderTop - 1 + (FighterY >> 1), 
        Pattern_FighterOnMap
    );
}

}