#include "Bang.h"
#include "Vram.h"
#include "Sprite.h"
#include "Stage.h"
#include "Chars.h"

namespace aerial {

constexpr byte Count = Sprite_Item - Sprite_Bang;
constexpr byte Size = 1 * CoordRate;
constexpr byte InvalidY = 0xff;
constexpr byte Time = CoordRate * 2;

constexpr byte RangeX = StageWidth * CoordRate - 1;
// constexpr byte RangeY = StageHeight * CoordRate;

Bang Bangs[Count];

void InitBangs()
{
    byte sprite;
    sprite = Sprite_Bang;
    for (auto& bang : Bangs) {
        ptr<Bang> pBang = &bang;
        ptr<byte> pSprite;
        pBang->_.y = InvalidY;
        pBang->_.sprite = sprite;
        ++sprite;
    }
}


static void Show(ptr<Bang> pBang)
{
    ShowSprite(&pBang->_, pBang->pattern);
}


static void Start(byte x, byte y, byte pattern)
{
    if (x >= RangeX) return;
    // if (y >= RangeY) return;
    for (auto& bang : Bangs) {
        ptr<Bang> pBang = &bang;
        if (pBang->_.y != InvalidY) continue;
        pBang->_.x = x;
        pBang->_.y = y;
        pBang->_.clock = 0;
        pBang->pattern = pattern;
        Show(pBang);
        return;
    }
}


void StartSmallBang(byte x, byte y)
{
    Start(x - Size, y - Size, Pattern_SmallBang);
}


void StartLargeBang(byte x, byte y)
{
    Start(x - Size * 2, y - Size * 2, Pattern_LargeBang);
    Start(x, y - Size * 2, Pattern_LargeBang + 1);
    Start(x - Size * 2, y, Pattern_LargeBang + 2);
    Start(x, y, Pattern_LargeBang + 3);
}


void UpdateBangs()
{
    for (auto& bang : Bangs) {
        ptr<Bang> pBang = &bang;
        if (pBang->_.y == InvalidY) continue;
        ++pBang->_.clock;
        if (pBang->_.clock >= Time) {
            HideSprite(pBang->_.sprite);
            pBang->_.y = InvalidY;
        }
        else {
            Show(pBang);
        }
    }
}

}