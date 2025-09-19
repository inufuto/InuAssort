#include "../cate.h"

namespace impetus {

extern byte FighterX, FighterY;

extern void InitFighter();
extern void MoveFighter();
extern bool HitBulletFighter(byte x, byte y);
extern bool HitEnemyFighter(byte x, byte y);

}