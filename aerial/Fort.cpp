#include "Fort.h"
#include "Chars.h"
#include "Vram.h"
#include "Main.h"
#include "Stage.h"
#include "Movable.h"
#include "Sound.h"
#include "Bang.h"
#include "Math.h"
#include "EnemyBullet.h"
#include "MyFighter.h"

namespace aerial {

constexpr byte Count = 6;
constexpr byte FortWidth = 8;
constexpr byte FortHeight = 4;
constexpr byte InterY = FortHeight * 2;
constexpr byte InvalidY = 0xff;
constexpr byte TopY = 0;
constexpr byte RangeX = StageWidth;
constexpr byte Left = 12;   //VramWidth - 20;
constexpr byte MaxLife = 20;
constexpr byte Pts = 80;
constexpr byte FireMask = (CoordRate << 2) - 1;

byte FortPattern[64 * FortWidth * FortHeight + 4];
Fort Forts[Count];
byte FortCount;
byte FortDotOffset;
static bool moving;

void InitForts()
{
    for (auto& fort: Forts) {
        ptr<Fort> pFort = &fort;
        pFort->y = InvalidY;
        pFort->oldY = InvalidY;
    }
    FortCount = 0;
    moving = false;
}


static void End(ptr<Fort> pFort)
{
    pFort->y = InvalidY;
    --FortCount;
}


void StartForts()
{
    byte i, x, y;
    ptr<Fort> pFort;
    FortCount = 0;
    i = (CurrentStage + 2) >> 1;
    if (i > Count) {
        i = Count;
    }
    pFort = Forts;
    x = RangeX;
    y = 0;
    do {
        byte targetX;
        targetX = x - (RangeX - Left);
        if (targetX >= RangeX - FortWidth) break;
        pFort->x = x;
        pFort->targetX = targetX;
        pFort->y = y;
        pFort->life = MaxLife;
        pFort->clock = 0;
        ++FortCount;
        ++pFort;
        y += FortHeight * 3 / 2;
        if (y + FortHeight > MinGroundY) {
            x += FortWidth * 4 / 3;
            y = 0;
        }
        --i;
    } while (i != 0);
    FortDotOffset = 0;
    moving = true;
    BackgroundChanged = true;
}


static void Fire(ptr<Fort> pFort)
{
    if (
        (pFort->clock & FireMask) == 0 &&
        pFort->x < (RangeX - 2) //&&
        //Rnd() < CurrentStage + 4
    ) {
        byte x, y;
        ptr<Bullet> pBullet;
        x = (pFort->x + 2) << CoordShift;
        y = (pFort->y + 2) << CoordShift;
        pBullet = StartEnemyBullet(x, y);
        if (pBullet != nullptr) {
            pBullet->dx = -1;
            pBullet->dy = Sign(y, MyFighter.y);
            if (pBullet->dy != 0) {
                byte lx, ly;
                lx = Abs(x, MyFighter.x);
                ly = Abs(y, MyFighter.y);
                if (lx < ly) {
                    pBullet->numeratorX = ShortVelocity * 4 / 3;
                    pBullet->numeratorY = LongVelocity * 4 / 3;
                }
                else if (lx > ly) {
                    pBullet->numeratorX = LongVelocity * 4 / 3;
                    pBullet->numeratorY = ShortVelocity * 4 / 3;
                }
                else {
                    pBullet->numeratorX = LoVelocity * 4 / 3;
                    pBullet->numeratorY = LoVelocity * 4 / 3;
                }
            }
            else {
                pBullet->numeratorX = HiVelocity * 4 / 3;
                pBullet->numeratorY = HiVelocity * 4 / 3;
            }
        }
    }
}


void MoveForts()
{
    if (moving) {
        FortDotOffset = (FortDotOffset + 1) & CoordMask;
        if (FortDotOffset == 0) {
        for (auto& fort: Forts) {
            ptr<Fort> pFort = &fort;
                if (pFort->y == InvalidY) continue;
                --pFort->x;
                if (pFort->x <= pFort->targetX) {
                    moving = false;
                }
                Fire(pFort);
            }
            if (!moving) return;
        }
    }
    else {
        for (auto& fort: Forts) {
            ptr<Fort> pFort = &fort;
            if (pFort->y == InvalidY) continue;
            Fire(pFort);
            ++pFort->clock;
        }
    }
    BackgroundChanged = true;
}


bool HitBulletFort(byte x, byte y)
{
    byte xx, yy;
    xx = (x >> CoordShift) - 1;
    yy = ((y + CoordRate / 2) >> CoordShift);
    for (auto& fort: Forts) {
        ptr<Fort> pFort = &fort;
        if (pFort->y == InvalidY) continue;
        if (
            xx >= pFort->x &&
            xx < pFort->x + (FortWidth - 2) &&
            yy  >= pFort->y &&
            yy < pFort->y + (FortHeight)
        ) {
            if (--pFort->life ==0) {
                Sound_LargeBang();
                StartLargeBang(
                    (pFort->x + FortWidth / 2) << CoordShift,
                    (pFort->y + FortHeight / 2) << CoordShift
                );
                End(pFort);
                AddScore(Pts);
            }
            else {
                Sound_SmallBang();
                StartSmallBang(x + CoordRate, y + CoordRate);
            }
            // Sound_Hit();
            return true;
        }
    }
    return false;
}


void DrawForts()
{
    static const byte Chars[] = {
		// shift0
		Char_Space, Char_Fort010, Char_Fort020, Char_Fort030, Char_Fort040, Char_Fort030, Char_Fort060, Char_Fort070, 
		Char_Space, Char_Fort090, Char_Fort100, Char_Fort110, Char_Fort120, Char_Fort110, Char_Fort140, Char_Fort150, 
		Char_Space, Char_Space, Char_Fort180, Char_Fort190, Char_Fort200, Char_Fort210, Char_Fort220, Char_Space, 
		Char_Space, Char_Space, Char_Fort260, Char_Fort270, Char_Fort280, Char_Fort290, Char_Fort300, Char_Space, 
		// shift1
		Char_Fort001, Char_Fort011, Char_Fort021, Char_Fort030, Char_Fort041, Char_Fort051, Char_Fort061, Char_Fort071, 
		Char_Fort081, Char_Fort091, Char_Fort101, Char_Fort110, Char_Fort121, Char_Fort131, Char_Fort141, Char_Fort151, 
		Char_Space, Char_Space, Char_Fort181, Char_Fort191, Char_Fort201, Char_Fort211, Char_Fort221, Char_Space, 
		Char_Space, Char_Fort251, Char_Fort261, Char_Fort271, Char_Fort281, Char_Fort291, Char_Space, Char_Space, 
		// shift2
		Char_Fort002, Char_Fort012, Char_Fort022, Char_Fort030, Char_Fort042, Char_Fort052, Char_Fort062, Char_Fort072, 
		Char_Fort082, Char_Fort092, Char_Fort102, Char_Fort110, Char_Fort122, Char_Fort132, Char_Fort142, Char_Fort152, 
		Char_Space, Char_Fort172, Char_Fort182, Char_Fort192, Char_Fort202, Char_Fort212, Char_Space, Char_Space, 
		Char_Space, Char_Fort252, Char_Fort262, Char_Fort272, Char_Fort282, Char_Fort292, Char_Space, Char_Space, 
		// shift3
		Char_Fort003, Char_Fort013, Char_Fort023, Char_Fort033, Char_Fort030, Char_Fort053, Char_Fort063, Char_Fort073, 
		Char_Fort083, Char_Fort093, Char_Fort103, Char_Fort113, Char_Fort110, Char_Fort133, Char_Fort143, Char_Fort153, 
		Char_Space, Char_Fort173, Char_Fort183, Char_Fort193, Char_Fort203, Char_Fort213, Char_Space, Char_Space, 
		Char_Space, Char_Fort253, Char_Fort263, Char_Fort273, Char_Fort283, Char_Fort293, Char_Space, Char_Space, 
    };
    for (auto& fort: Forts) {
        ptr<Fort> pFort = &fort;
        byte y;
        y = pFort->y;
        if (y != InvalidY) {
            byte x, width;
            x = pFort->x;
            width = RangeX - x;
            if (x < RangeX && width > 0) {
                ptr<byte> pRow;
                byte cRow;
                if (width > FortWidth) {
                    width = FortWidth;
                }
                pRow = pNextPage + VramOffset(x, y);
                auto pChars0 = Chars + 32 * (FortDotOffset >> 1);
                for (auto j = 0; j < FortHeight; ++j) {
                    auto pChars1 = pChars0;
                    ptr<byte> pVram;
                    byte i;
                    pVram = pRow;
                    for (i = 0; i < width; ++i) {
                        *pVram = *pChars1++;
                        ++pVram;
                    }
                    pRow += VramRowSize;
                    pChars0 += FortWidth;
                }
            }
        }
        pFort->oldX = pFort->x;
        pFort->oldY = pFort->y;
    }
}

}