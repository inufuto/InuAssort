#include "Movable.h"

namespace svellas {

struct Monster : Movable {
};

extern Monster Monsters[];

extern void InitMonsters();
extern void MoveMonsters();

}