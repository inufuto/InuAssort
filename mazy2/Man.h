#include "Movable.h"

namespace mazy2 {

struct ManDirection : Direction {
    byte key;
};
struct Man : Movable {
    constptr<ManDirection> pDirection;
};

extern Man Man;

extern void InitMan();
extern void MoveMan();
extern void LooseMan();

}
