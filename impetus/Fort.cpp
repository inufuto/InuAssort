#include "Fort.h"
#include "Sprite.h"
#include "Vram.h"
#include "Chars.h"
#include "Stage.h"
#include "Bang.h"
#include "Main.h"
#include "EnemyBullet.h"
#include "Math.h"
#include "Sound.h"
#include "Vram.h"

namespace impetus {

constexpr byte Width = 6;
constexpr byte Height = 6;
constexpr byte Left = (WindowWidth - Width) / 2;
constexpr byte FortX = Left * CoordRate;
constexpr byte MaxY = (4 + Height) * CoordRate;
constexpr byte CharCount = Width * (Height + 1);
constexpr byte MaxLife = 10;
constexpr word Point = 50;
constexpr auto SpriteCount = 3 * 3;

byte FortY;
byte FortLife;
static byte oldY;
static byte localClock;
static byte bulletX;

static void Hide()
{
    FortY = 0;
    auto sprite = Sprite_Fort;
    for (auto i = 0; i < SpriteCount; ++i) {
        HideSprite(sprite++);
    }
}

void InitFort()
{
    FortLife = 0;
    Hide();
}


static void Show()
{
    auto sprite = Sprite_Fort;
    auto pattern = Pattern_Fort + 3 * 2;
    int bottom = FortY;
    while (bottom > 0 && pattern >= Pattern_Fort) {
        auto top = bottom - CoordRate * 2;
        auto x = FortX;
        for (auto ix = 0; ix < Width / 2; ++ix) {
            ShowSprite(sprite++, x, top, pattern++);
            x += CoordRate * 2;
        }
        pattern -= 6;
        bottom -= CoordRate * 2;
    }
}

void StartFort()
{
    FortY = 1;
    FortLife = MaxLife;
    localClock = 0;
    bulletX = FortX;
    Show();
}


void MoveFort()
{
    if (FortLife != 0) {
        if (FortY < MaxY) {
            ++FortY;
            Show();
        }
        ++localClock;
        if ((localClock & CoordMask) == 0) {
            byte y;
            y = FortY - CoordRate;
            for (auto i = 0; i < Height / 2 - 1; ++i) {
                bulletX += CoordRate;
                if (bulletX >= FortX + Width * CoordRate) {
                    bulletX = FortX;
                }
                if (Rnd() < CurrentStage + 3) {
                    StartEnemyBullet(bulletX, y);
                }
                y -= CoordRate;
            }
        }
    }
}


bool HitFort(byte x, byte y)
{
    if (FortLife == 0) return false;
    x += CoordRate - 1;
    if (
        x >= FortX && x < FortX + Width * CoordRate && y < FortY
    )  {
        --FortLife;
        if (FortLife == 0) {
            Sound_LargeBang();
            StartBang(FortX + CoordRate * Width / 2, FortY - CoordRate * Height / 2, true);
            AddScore(Point);
            Hide();
        }
        else {
            Sound_SmallBang();
            StartBang(x, y, false);
        }
        // Sound_Hit();
        return true;
    }
    return false;
}

}