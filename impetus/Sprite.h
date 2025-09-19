#include "../Sprite.h"

namespace impetus {

constexpr byte CoordShift = 3;
constexpr byte CoordRate = 1 << CoordShift;
constexpr byte CoordMask = CoordRate - 1;

constexpr auto Sprite_Item = 0;
constexpr auto Sprite_Bang = 1;
constexpr auto Sprite_FighterBullet = 5;
constexpr auto Sprite_EnemyBullet = 7;
constexpr auto Sprite_Fighter = 11;
constexpr auto Sprite_SkyEnemy = 12;
constexpr auto Sprite_Barrier = 15;
constexpr auto Sprite_Fort = 27;
constexpr auto Sprite_GroundEnemy = 36;
constexpr auto Sprite_End = 40;

constexpr auto MaxItemCount = 1;
constexpr auto MaxBangCount = 4;
constexpr auto MaxFighterBulletCount = 2;
constexpr auto MaxEnemyBulletCount = 4;
constexpr auto MaxFighterCount = 1;
constexpr auto MaxSkyEnemyCount = 3;
constexpr auto MaxBarrierCount = 2;
constexpr auto MaxFortCount = 1;
constexpr auto MaxGroundEnemyCount = 4;

}