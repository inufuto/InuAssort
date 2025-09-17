#include "Movable.h"

namespace osotos {

struct Monster : Movable {};

extern Monster Monsters[];

extern void InitMonsters();
extern void MoveMonsters();
extern bool HitMonster(ptr<Movable> pMovable);

}