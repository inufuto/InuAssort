#include "Movable.h"

namespace mieyen {

struct Man : Movable {};

extern Man Man;
extern constptr<Direction> pManDirection;

extern void InitMan();
extern void MoveMan();
// extern void FreezeMan();
extern void LooseMan();

}