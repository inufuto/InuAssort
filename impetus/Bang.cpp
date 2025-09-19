#include "Bang.h"
#include "Vram.h"
#include "Sprite.h"
#include "Stage.h"
#include "Chars.h"

namespace impetus {

constexpr byte Count = MaxBangCount;
constexpr byte Size = 1 * CoordRate;
constexpr byte NextSprite = Sprite_Bang + MaxBangCount;

constexpr byte Status_None = 0x00;
constexpr byte Status_Small = 0x10;
constexpr byte Status_Large_Small = 0x20;
constexpr byte Status_Large_Large = 0x30;

constexpr byte StatusMask = 0xf0;
constexpr byte CountMask = 0x0f;

constexpr byte RangeX = WindowWidth * CoordRate - 1;
constexpr byte RangeY = WindowHeight * CoordRate;

Bang Bangs[Count];

void InitBangs()
{
    for (auto& bang : Bangs) {
        ptr<Bang> pBang = &bang;
        ptr<byte> pSprite;
        pBang->status = Status_None;
    }
}


void StartBang(byte x, byte y, bool large)
{
    for (auto& bang : Bangs) {
        ptr<Bang> pBang = &bang;
        if ((pBang->status & 0xf0) != Status_None) continue;

        pBang->x = x;
        pBang->y = y;
        pBang->status = large ? Status_Large_Small : Status_Small;
        return;
    }
}



static byte Show(byte x, byte y, byte sprite, byte pattern)
{
    if (sprite < NextSprite) {
        x -= Size;
        y -= Size;
        if (x < RangeX && y < RangeY) {
            ShowSprite(sprite, x, y, pattern);
            return sprite + 1;
        }
    }
    return sprite;
}


void UpdateBangs()
{
    byte sprite;
    sprite = Sprite_Bang;
    for (auto& bang : Bangs) {
        ptr<Bang> pBang = &bang;
        byte mode, count;
        mode = pBang->status & 0xf0;
        if (mode == Status_None) continue;
        count = pBang->status & 0x0f;

        if (mode == Status_Large_Large) {
            sprite = Show(pBang->x - Size, pBang->y - Size, sprite, Pattern_LargeBang + 0);
            sprite = Show(pBang->x + Size, pBang->y - Size, sprite, Pattern_LargeBang + 1);
            sprite = Show(pBang->x - Size, pBang->y + Size, sprite, Pattern_LargeBang + 2);
            sprite = Show(pBang->x + Size, pBang->y + Size, sprite, Pattern_LargeBang + 3);
        }
        else {
            sprite = Show(pBang->x, pBang->y, sprite, Pattern_SmallBang);
        }

        ++count;
        if (count >= 8) {
            if (mode == Status_Large_Small) {
                pBang->status = Status_Large_Large;
            }
            else {
                pBang->status = Status_None;
            }
        }
        else {
            pBang->status = mode | count;
        }
    }
    while (sprite < NextSprite) {
        HideSprite(sprite);
        ++sprite;
    }
}

}