#include "GroundEnemy.h"
#include "Sprite.h"
#include "Chars.h"
#include "Stage.h"
#include "MyBullet.h"
#include "Sound.h"
#include "Bang.h"
#include "Main.h"
#include "Math.h"
#include "MyFighter.h"
#include "EnemyBullet.h"
#include "Item.h"

namespace aerial {

constexpr byte Count = Sprite_MyBullet - Sprite_GroundEnemy;
constexpr byte InvalidY = 0xff;
constexpr byte RangeX = (StageWidth - 1) * CoordRate;
constexpr byte RangeY = (StageHeight - 1) * CoordRate;
constexpr byte FireMask = (CoordRate << 2) - 1;

constexpr byte Type_Track = 0;
constexpr byte Type_Rocket = 1;

struct Type {
    byte pattern;
    byte point;
};

static const Type types[] = {
    { Pattern_Track, 5 },
    { Pattern_Rocket, 20 },
};

GroundEnemy GroundEnemies[Count];

void InitGroundEnemies()
{
    byte sprite;
    sprite = Sprite_GroundEnemy;
    for (auto& enemy : GroundEnemies) {
        ptr<GroundEnemy> pEnemy = &enemy;
        pEnemy->_.sprite = sprite;
        pEnemy->_.y = InvalidY;
        ++sprite;
    }
}


static void Show(ptr<GroundEnemy> pEnemy)
{
    constptr<Type> pType;
    pType = types + (pEnemy->type & 0x0f);
    ShowSprite(&pEnemy->_, pType->pattern);
}


static void End(ptr<GroundEnemy> pEnemy)
{
    pEnemy->_.y = InvalidY;
    HideSprite(pEnemy->_.sprite);
}


void StartGroundEnemy(byte y, byte type)
{
    for (auto& enemy : GroundEnemies) {
        ptr<GroundEnemy> pEnemy = &enemy;
        constptr<Type> pType;
        if (pEnemy->_.y != InvalidY) continue;
        pType = types + (pEnemy->type & 0x0f);
        pEnemy->type = type;
        pEnemy->_.x = RangeX;
        pEnemy->_.y = (y - 2) << CoordShift;
        pEnemy->_.clock = 0;
        Show(pEnemy);
        return;
    }
}


void ScrollGroundEnemies()
{
    for (auto& enemy : GroundEnemies) {
        ptr<GroundEnemy> pEnemy = &enemy;
        if (pEnemy->_.y == InvalidY) continue;
        --pEnemy->_.x;
        if (
            pEnemy->_.x < RangeX && 
            !HitMovableMyFighter(pEnemy->_.x, pEnemy->_.y)
        ) {
            Show(pEnemy);
        }
        else {
            End(pEnemy);
        }
    }
}


void MoveGroundEnemies()
{
    for (auto& enemy : GroundEnemies) {
        ptr<GroundEnemy> pEnemy = &enemy;
        if (pEnemy->_.y == InvalidY) continue;
        switch (pEnemy->type) {
        case Type_Track:
            if ((pEnemy->_.clock & CoordMask) == 0) {
                if (
                    (pEnemy->_.clock & FireMask) == 0 &&
                    (Rnd()) < CurrentStage + 1 &&
                    MyFighter.x < pEnemy->_.x
                ) {
                    ptr<Bullet> pBullet;
                    byte x, y;
                    x = pEnemy->_.x + CoordRate;
                    y = pEnemy->_.y;
                    pBullet = StartEnemyBullet(x, y);
                    if (pBullet != nullptr) {
                        byte lx, ly;
                        pBullet->dx = -1;
                        pBullet->dy = -1;
                        lx = Abs(x, MyFighter.x);
                        ly = Abs(y, MyFighter.y);
                        if (lx >> 1 <= ly) {
                            pBullet->numeratorX = ShortVelocity * 4 / 3;
                            pBullet->numeratorY = LongVelocity * 4 / 3;
                        }
                        else if (ly >> 1 <= lx) {
                            pBullet->numeratorX = LongVelocity * 4 / 3;
                            pBullet->numeratorY = ShortVelocity * 4 / 3;
                        }
                        else {
                            pBullet->numeratorX = LoVelocity * 4 / 3;
                            pBullet->numeratorY = LoVelocity * 4 / 3;
                        }
                    }
                }
            }
            break;
        case Type_Rocket:
            if ((pEnemy->_.clock & CoordMask) == 0) {
                if (
                    pEnemy->_.x - (pEnemy->_.y >> 1) < RangeX / 3 ||
                    Rnd() == 0
                ) {
                    pEnemy->type |= 0x80;
                }
            }
            break;
        case Type_Rocket | 0x80:
            if (
                --pEnemy->_.y < RangeY &&
                !HitMovableMyFighter(pEnemy->_.x, pEnemy->_.y)
            ) {
                Show(pEnemy);
            }
            else {
                End(pEnemy);
            }
            break;
        }
        ++pEnemy->_.clock;
    }
}


bool HitBulletGroundEnemy(byte x, byte y)
{
    for (auto& enemy : GroundEnemies) {
        ptr<GroundEnemy> pEnemy = &enemy;
        if (pEnemy->_.y == InvalidY) continue;
        if (HitMyBullet(&pEnemy->_, x, y)) {
            constptr<Type> pType;
            if (
                RemainCount < 10 && 
                pEnemy->type == (Type_Rocket | 0x80) &&
                (Rnd() & 1) == 0
            ) {
                StartItem(pEnemy->_.x, pEnemy->_.y);
            }
            pType = types + (pEnemy->type & 0x0f);
            Sound_SmallBang();
            // Sound_Hit();
            StartSmallBang(pEnemy->_.x + CoordRate, pEnemy->_.y + CoordRate);
            End(pEnemy);
            AddScore(pType->point);
            return true;    
        }
    }
    return false;
}

}