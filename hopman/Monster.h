#include "Movable.h"

namespace hopman {

struct Monster {
    Movable _;
    byte left, right;
    sbyte dx;
    byte pattern;
};

extern void InitMonsters();
extern void ShowMonsters();
extern void MoveMonsters();

}