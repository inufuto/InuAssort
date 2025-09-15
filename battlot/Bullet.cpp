#include "Bullet.h"
#include "Sprite.h"
#include "Stage.h"
#include "Direction.h"
#include "Stage.h"
#include "Robo.h"
#include "Fort.h"
#include "Chars.h"

namespace battlot {

constexpr byte Size = 1;
constexpr byte SizeInCoord = Size * CoordRate;
constexpr byte StepShift = 0;   //CoordShift - 3;

Bullet MyBullets[Sprite_EnemyBullet - Sprite_MyBullet];
Bullet EnemyBullets[Sprite_Bang - Sprite_EnemyBullet];

static void Draw(ptr<Bullet> pBullet)
{
    if ((pBullet->status & Bullet_Live_Mask) != 0) {
        ShowSprite(pBullet->sprite, pBullet->x, pBullet->y + StageTop * CoordRate, 
            Pattern_Bullet + (pBullet->status & Bullet_Pattern_Mask));
    }
    else {
        HideSprite(pBullet->sprite);
    }
}


void IntBullets()
{
    for (auto& bullet: MyBullets) {
        ptr<Bullet> pBullet = &bullet;
        pBullet->status = 0;
    }
    for (auto& bullet: EnemyBullets) {
        ptr<Bullet> pBullet = &bullet;
        pBullet->status = 0;
    }
}

static bool Hit(ptr<Bullet> pBullet);

static void Start(ptr<Bullet> pBullet, byte x, byte y, byte sprite, byte direction, byte side)
{
    static const byte Sizes[] = {
        SizeInCoord * 1 - 4, SizeInCoord * 2 - 4,
        SizeInCoord * 1 - 4, SizeInCoord * 2 - 4,
        SizeInCoord * 2 - 4, SizeInCoord * 1 - 4,
        SizeInCoord * 2 - 4, SizeInCoord * 1 - 4,
    };

    byte pattern;
    
    pBullet->x = x;
    pBullet->y = y;
    
    auto pDirection = DirectionPtr(direction);
    pBullet->dx = *pDirection << StepShift;
    ++pDirection;
    pBullet->dy = *pDirection << StepShift;

    auto pSize = Sizes + direction;
    pBullet->width = *pSize;
    ++pSize;
    pBullet->height = *pSize;

    pBullet->sprite = sprite;
    pattern = (direction & 4) != 0 ? 1 : 0;
    pBullet->status = direction | pattern | Bullet_Live_Mask | side;
    // Hit(pBullet);
    Draw(pBullet);
}

void StartMyBullet(byte x, byte y, byte direction)
{
    byte sprite;

    sprite = Sprite_MyBullet;
    for (auto& bullet: MyBullets) {
        ptr<Bullet> pBullet = &bullet;
        if ((pBullet->status & Bullet_Live_Mask) == 0) {
            Start(pBullet, x, y, sprite, direction, 0);
            return;
        }
        ++sprite;
    }
}


void StartEnemyBullet(byte x, byte y, byte direction)
{
    byte sprite;

    sprite = Sprite_EnemyBullet;
    for (auto& bullet: EnemyBullets) {
        ptr<Bullet> pBullet = &bullet;
        if ((pBullet->status & Bullet_Live_Mask) == 0) {
            Start(pBullet, x, y, sprite, direction, Bullet_Side_Mask);
            return;
        }
        ++sprite;
    }
}

static bool HitWall(byte x, byte y)
{
    byte wall;
    wall = GetWall(x, y);
    if (wall == 0) return false;
    if (wall < Wall_Hard) {
        --wall;
        SetWall(x, y, wall);
    }
    return true;
}

static bool HitB(ptr<Bullet> pBullet, ptr<Bullet> p)
{
    if ((pBullet->status & Bullet_Live_Mask) == 0) return false;
    if (
        p->x + p->width >= pBullet->x && 
        pBullet->x + pBullet->width >= p->x &&
        p->y + p->height >= pBullet->y && 
        pBullet->y + pBullet->height >= p->y
    ) {
        pBullet->status &= ~Bullet_Live_Mask;
        Draw(pBullet);
        return true;
    }
    return false;
}

static bool HitAnyBullet(ptr<Bullet> p)
{
    for (auto& bullet : MyBullets) {
        ptr<Bullet> pBullet = &bullet;
        if (pBullet != p && HitB(pBullet, p)) {
            return true;
        }
    }
    for (auto& bullet : EnemyBullets) {
        ptr<Bullet> pBullet = &bullet;
        if (pBullet != p && HitB(pBullet, p)) {
            return true;
        }
    }
    return false;
}

static bool Hit(ptr<Bullet> pBullet)
{
    byte x, y, width, height, side;
    if ((pBullet->x & CoordMask) != 0 || (pBullet->y & CoordMask) != 0) return false;

    x = pBullet->x >> CoordShift;
    y = pBullet->y >> CoordShift;
    width = (pBullet->width) >> CoordShift;
    height = (pBullet->height) >> CoordShift;
    side = pBullet->status & Bullet_Side_Mask;
    {
        byte addedX, addedY;
        bool hit;
        hit = false;
        if (HitWall(x, y)) {
            hit = true;
        }
        addedX = x + width;
        addedY = y + height;
        if (HitWall(addedX, addedY)) {
            hit = true;
        }
        if (hit) goto hit;
    }
    {
        if (
            HitMyRoboB(pBullet) || HitEnemyRoboB(pBullet) || 
            HitAnyBullet(pBullet)
        ) {
            goto hit;
        }
    }
    {
        if (
            HitMyFortB(x, y, width, height, side) || 
            HitEnemyFortB(x, y, width, height, side)
        ) {
            goto hit;
        }
    }
    return false;

    hit:
    pBullet->status &= ~Bullet_Live_Mask;
    return true;
}


static void Move(ptr<Bullet> pBullet, bool my)
{
    if (!Hit(pBullet)) {
        pBullet->x += pBullet->dx;
        pBullet->y += pBullet->dy;
        if (
            pBullet->x >= StageWidth * CoordRate - (SizeInCoord - 1) || 
            pBullet->y >= StageHeight * CoordRate - (SizeInCoord - 1)
        ) {
            pBullet->status &= ~Bullet_Live_Mask;
        }
        else {
            Hit(pBullet);
        }
    }
    Draw(pBullet);
}

void MoveMyBullets()
{
    for (auto& bullet: MyBullets) {
        ptr<Bullet> pBullet = &bullet;
        if ((pBullet->status & Bullet_Live_Mask) != 0) {
            Move(pBullet, true);
        }
    }
}


void MoveEnemyBullets()
{
    for (auto& bullet: EnemyBullets) {
        ptr<Bullet> pBullet = &bullet;
        if ((pBullet->status & Bullet_Live_Mask) != 0) {
            Move(pBullet, false);
        }
    }
}

}