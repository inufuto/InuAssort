#include "Bang.h"
#include "Sprite.h"
#include "Stage.h"
#include "Chars.h"

namespace battlot {

constexpr byte MaxCount = SpriteCount - Sprite_Bang;
constexpr byte Size = 2;
constexpr byte SizeInCoord = Size * CoordRate;
constexpr byte Status_None = 0x00;
constexpr byte Status_Small = 0x10;
constexpr byte Status_Large_Small = 0x20;
constexpr byte Status_Large_Large = 0x30;

constexpr byte StatusMask = 0xf0;
constexpr byte CountMask = 0x0f;

constexpr byte InvalidSprite = 0x80;

Bang Bangs[MaxCount];

void InitBangs()
{
    for (auto& bang: Bangs) {
        ptr<Bang> pBang = &bang;
        pBang->status = Status_None;
    }
}


void StartBang(byte x, byte y, bool large)
{
    for (auto& bang: Bangs) {
        ptr<Bang> pBang = &bang;
        if ((pBang->status & 0xf0) != Status_None) continue;

        pBang->x = x;
        pBang->y = y;
        pBang->status = large ? Status_Large_Small : Status_Small;
        return;
    }
}


void UpdateBangs()
{
    byte x, y, sprite;
    sprite = Sprite_Bang;
    for (auto& bang: Bangs) {
        ptr<Bang> pBang = &bang;
        byte mode, count;
        mode = pBang->status & 0xf0;
        if (mode == Status_None) continue;
        count = pBang->status & 0x0f;

        x = pBang->x;
        y = pBang->y + StageTop * CoordRate;
        if (mode == Status_Large_Large) {
            byte pattern;
            x -= SizeInCoord / 2;
            y -= SizeInCoord / 2;
            pattern = Pattern_LargeBang;
            for (auto i = 0; i < 2; ++i) {
                for (auto j = 0; j < 2; ++j) {
                    ShowSprite(sprite, x, y, pattern);
                    ++sprite;
                    ++pattern;
                    x += SizeInCoord;
                }
                x -= SizeInCoord * 2;
                y += SizeInCoord;
            }
        }
        else {
            ShowSprite(sprite, x, y, Pattern_SmallBang);
            ++sprite;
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
    while (sprite < SpriteCount) {
        HideSprite(sprite);
        ++sprite;
    }
}

}