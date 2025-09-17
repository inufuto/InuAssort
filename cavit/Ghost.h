#include "Monster.h"

namespace cavit {

constexpr byte Ghost_Status_Throgh = 0x10;
constexpr byte Ghost_Status_Wait = 0x20;

extern Movable Ghosts[];

extern constptr<byte> InitGhosts(constptr<byte> pStage);
extern void StartGhosts();
extern void MoveGhosts();
extern void HitGhost(ptr<Movable> pMovable);
extern bool AdjacentGhost(byte sprite, byte x, byte y);

}