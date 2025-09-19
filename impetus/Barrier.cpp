#include "Barrier.h"
#include "Sprite.h"
#include "Vram.h"
#include "Math.h"
#include "Main.h"
#include "Chars.h"
#include "Stage.h"
#include "Bang.h"
#include "Fighter.h"
#include "Sound.h"

namespace impetus {

constexpr byte Count = MaxBarrierCount;
constexpr byte RangeY = (WindowHeight - 1) * CoordRate;
constexpr byte InvalidY = 0xff;
constexpr byte MaxLength = 10;
constexpr auto UnitSpriteCount = (MaxLength - 2) / 2;

Barrier Barriers[Count];

void InitBarriers()
{
    byte sprite;
    sprite = Sprite_Barrier;
    for (auto& barrier : Barriers) {
        ptr<Barrier> pBarrier = &barrier;
        pBarrier->sprite = sprite;
        pBarrier->y = InvalidY;
        pBarrier->newY = InvalidY;
        pBarrier->oldY = InvalidY;
        sprite += UnitSpriteCount;
    }
}


static void Show(ptr<Barrier> pBarrier)
{
    auto sprite = pBarrier->sprite;
    auto x = pBarrier->left;
    auto y = pBarrier->y;
    ShowSprite(sprite++, x, y, Pattern_BarrierLeft);
    x += CoordRate * 2;
    auto count = pBarrier->length - 1;
    while (count > 1) {
        if (count >= 2) {
            ShowSprite(sprite++, x, y, Pattern_BarrierCenter);
            x += CoordRate * 2;
            count -= 2;
        }
    }
    if (count < 1) {
        x -= CoordRate;
    }
    ShowSprite(sprite++, x, y, Pattern_BarrierRight);
}

static void End(ptr<Barrier> pBarrier)
{
    pBarrier->y = InvalidY;
    pBarrier->newY = InvalidY;
    auto sprite = pBarrier->sprite;
    for (auto i = 0; i < UnitSpriteCount; ++i) {
        HideSprite(sprite++);
    }
}

void StartBarrier()
{
    for (auto& barrier : Barriers) {
        ptr<Barrier> pBarrier = &barrier;
        if (pBarrier->y >= RangeY) {
            byte x, length;
            x = (Rnd() & 0x0f) << 1;
            length = CurrentStage + 3;
            if (length > MaxLength) length = MaxLength;
            if (x + length >= WindowWidth - 1) return;
            pBarrier->left = x << CoordShift;
            pBarrier->right = pBarrier->left + CoordRate + (length << CoordShift);
            pBarrier->y = 0;
            pBarrier->length = length;
            pBarrier->oldY = 0;
            pBarrier->newY = 0;
            Show(pBarrier);
            return;
        }
    }
}


void MoveBarriers()
{
    for (auto& barrier : Barriers) {
        ptr<Barrier> pBarrier = &barrier;
        if (pBarrier->y >= RangeY) continue;

        ++pBarrier->y;
        if (pBarrier->y >= RangeY) {
            End(pBarrier);
        }
        else {
            byte mod;
            if ((pBarrier->y & CoordMask) == CoordRate / 2) {
                ++pBarrier->newY;
            }
            Show(pBarrier);
            BackgroundChanged = true;
        }
    }
}


static void Destroy(ptr<Barrier> pBarrier, byte x)
{
    Sound_SmallBang();
    // Sound_Hit();
    if (x < CoordRate / 2) {
        x = CoordRate / 2;
    }
    StartBang(x + CoordRate / 2, pBarrier->y + CoordRate / 2, false);
    End(pBarrier);
    AddScore(pBarrier->length);
}


bool HitBulletBarrier(byte x, byte y)
{
    x += CoordRate - 1;
    for (auto& barrier : Barriers) {
        ptr<Barrier> pBarrier = &barrier;
        if (pBarrier->y >= RangeY) continue;

        if (
            y + CoordRate / 2 >= pBarrier->y &&
            y - CoordRate / 2 < pBarrier->y
        ) {
            byte leftRight;
            leftRight = pBarrier->left + CoordRate;
            if (
                x >= pBarrier->left &&
                x < leftRight
            ) {
                Destroy(pBarrier, pBarrier->left);
                return true;
            }
            if (
                x >= pBarrier->right &&
                x < pBarrier->right + CoordRate
            ) {
                Destroy(pBarrier, pBarrier->right);
                return true;
            }
            if (
                x >= leftRight &&
                x < pBarrier->right
            ) {
                return true;
            }
        }
    }
    return false;
}


bool HitFighterBarrier()
{
    for (auto& barrier : Barriers) {
        ptr<Barrier> pBarrier = &barrier;
        if (pBarrier->y >= RangeY) continue;

        if (
            FighterY + CoordRate >= pBarrier->y &&
            FighterY - CoordRate < pBarrier->y
        ) {
            byte leftRight, fighterRight;
            leftRight = pBarrier->left + CoordRate;
            fighterRight = FighterX + CoordRate * 2;
            if (
                pBarrier->left < fighterRight &&
                FighterX < leftRight
            ) {
                Destroy(pBarrier, pBarrier->left);
                return true;
            }
            if (
                pBarrier->right < fighterRight &&
                FighterX < pBarrier->right + CoordRate
            ) {
                Destroy(pBarrier, pBarrier->right);
                return true;
            }
            if (
                leftRight < fighterRight &&
                FighterX < pBarrier->right
            ) {
                return true;
            }
        }
    }
    return false;
}

}