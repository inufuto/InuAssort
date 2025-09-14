#include "Solver.h"
#include "ScanKeys.h"
#include "Chars.h"
#include "Sprite.h"
#include "Stage.h"
#include "Card.h"
#include "Sound.h"
#include "Vram.h"
#include "Monster.h"

namespace neuras {

constexpr byte Sprite = 4;

struct Direction
{
    byte key;
    sbyte dx, dy;
    sbyte pattern;
};

const Direction Directions[] = {
    { Keys_Left, -1, 0, Pattern_Solver_Left },
    { Keys_Right, 1, 0, Pattern_Solver_Right },
    { Keys_Up, 0, -1, Pattern_Solver_Up },
    { Keys_Down, 0, 1, Pattern_Solver_Down }
};

static const sbyte RotationPatterns[4] = {
    Pattern_Solver_Left,
    Pattern_Solver_Down,
    Pattern_Solver_Right,
    Pattern_Solver_Up
};

byte SolverX;
byte SolverY;
byte SolverStatus;
static const Direction* pDirection;
static bool ButtonOn;

void InitSolver(byte x, byte y) 
{
    SolverX = x;
    SolverY = y;
    SolverStatus = Solver_Status_Live;
    pDirection = Directions;
    ButtonOn = false;
    ShowSprite(Sprite, SolverX, SolverY, pDirection->pattern);
}

static bool Move(const Direction* pNewDirection) 
{
    byte newX, newY, seq;

    newX = SolverX + pNewDirection->dx;
    newY = SolverY + pNewDirection->dy;

    if (TestMap2(newX, newY)) {
        pDirection = pNewDirection;
        SolverX = newX; 
        SolverY = newY;
        seq = ((SolverX + SolverY + 4) >> 3) & 1;
        ShowSprite(Sprite, SolverX, SolverY, pDirection->pattern + seq);
        return true;
    }
    return false;
}

void MoveSolver() 
{
    byte key;
    bool keyOn;

    if (SolverStatus != Solver_Status_Live) return;
    
    key = ScanKeys();
    if ((SolverX & 3) == 0 && (SolverY & 3) == 0) {
        keyOn = false;
        for (auto pNewDirection = Directions; pNewDirection < Directions + 4; ++pNewDirection) {
            if ((key & pNewDirection->key) != 0) {
                keyOn = true;
                if (Move(pNewDirection)) {
                    goto moved;
                }
            }
        }
    }
    else {
        keyOn = true;
    }    
    if (keyOn) {
        Move(pDirection);
    }
    moved:
    PickCard();
    if ((key & Keys_Button0) != 0) {
        if (!ButtonOn) {
            ButtonOn = true;
            auto p = pDirection;
            ThrowCard(
                SolverX + (p->dx << 4), SolverY + (p->dy << 4),
                p->dx, p->dy
            );
        }
    } else {
        ButtonOn = false;
    }
}

void EndSolver()
{
    for (auto i = 0; i < 20; ++i) {
        ShowSprite(Sprite, SolverX, SolverY, RotationPatterns[i & 3]);
        // EraseSprites();
        // DrawSprites();
        // VVramToVram();
        // UpdateSprites();
        // DrawAll();
        Sound_Loose();
    }
}

}