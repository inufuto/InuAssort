#include "EnemyBullet.h"
#include "Sprite.h"
#include "Chars.h"
#include "MyFighter.h"

namespace aerial {

constexpr byte Count = Sprite_Bang - Sprite_EnemyBullet;
constexpr byte InvalidY = 0xff;


Bullet EnemyBullets[Count];

void InitEnemyBullets()
{
    byte sprite;
    sprite = Sprite_EnemyBullet;
    for (auto& bullet : EnemyBullets) {
        ptr<Bullet> pBullet = &bullet;
        pBullet->_.sprite = sprite;
        pBullet->_.y = InvalidY;
        ++sprite;
    }
}


static void Show(ptr<Bullet> pBullet)
{
    ShowSprite(&pBullet->_, Pattern_EnemyBullet);
}


ptr<Bullet> StartEnemyBullet(byte x, byte y)
{
    for (auto& bullet : EnemyBullets) {
        ptr<Bullet> pBullet = &bullet;
        if (pBullet->_.y != InvalidY) continue;
        StartBullet(pBullet, x, y);
        Show(pBullet);
        return pBullet;
    }
    return nullptr;
}


void MoveEnemyBullets()
{
    for (auto& bullet : EnemyBullets) {
        ptr<Bullet> pBullet = &bullet;
        if (pBullet->_.y == InvalidY) continue;
        if (
            MoveBullet(pBullet) &&
            !(
                (pBullet->_.clock & CoordMask) == 0 &&
                HitBulletMyFighter(pBullet->_.x, pBullet->_.y)
            )
        ) {
            Show(pBullet);
            ++pBullet->_.clock;
        }
        else {
            EndBullet(pBullet);
        }
    }
}

}