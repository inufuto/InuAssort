#include "Movable.h"

namespace osotos {

struct Man : Movable {};

extern Man Man;

extern void InitMan();
extern void MoveMan();
extern void LooseMan();
extern bool HitToMan(ptr<Movable> pMovable);

}