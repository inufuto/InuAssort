#include "Monster.h"

namespace cavit {

extern Movable Chasers[];

extern constptr<byte> InitChasers(constptr<byte> pStage);
extern void StartChasers();
extern void MoveChasers();
extern void HitChaser(ptr<Movable> pMovable);
extern bool AdjacentChaser(byte sprite, byte x, byte y);

}