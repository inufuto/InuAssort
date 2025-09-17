#include "Fixed.h"
#include "Movable.h"

namespace cavit {

extern Fixed FixedRocks[];
extern Movable FallingRocks[];

extern constptr<byte> InitRocks(constptr<byte> pStage);
extern void DrawRocks();
extern void TestRocks();
extern void MoveRocks();
extern bool IsNearRock(ptr<Movable> pMovable, byte x, byte y);
extern void OnHitRock(ptr<Movable> pFallingRock, ptr<Movable> pMonster);
extern bool AdjacentRock(byte sprite, byte x, byte y);

}