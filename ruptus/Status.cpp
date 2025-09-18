#include "Status.h"
#include "Vram.h"
#include "Stage.h"
#include "Main.h"
#include "Chars.h"
#include "Print.h"
#include "Sprite.h"
#include "Rader.h"

namespace ruptus {

static ptr<byte> PrintS(ptr<byte> pVram, constptr<char> p)
{
    byte c;
    while ((c = *p) != 0) {
        pVram = PrintC(pVram, c);
        ++p;
    }
    return pVram;
}

void PrintStatus() 
{
    // ClearScreen();

    PrintS(Vram + 32 * VramStep, "SCORE");
    PrintS(Vram + VramRowSize * 3 + 32 * VramStep, "HI-SCORE");
    PrintS(Vram + VramRowSize * 6 + 32 * VramStep, "STAGE");
    PrintByteNumber2(Vram + VramRowSize * 6 + 38 * VramStep, CurrentStage + 1);
    PrintScore();
    PrintRemain();
    PrintRader();
}

void PrintScore()
{
    ptr<byte> pVram;
    
    pVram = PrintNumber5(Vram + VramRowSize + 34 * VramStep, Score);
    PrintC(pVram, '0');

    pVram = PrintNumber5(Vram + VramRowSize * 4 + 34 * VramStep, HiScore);
    PrintC(pVram, '0');
}

void PrintRemain()
{
    ptr<byte> pVram;
    byte i;
    pVram = Vram + VramRowSize * 9 + 32 * VramStep;
    if (RemainFighterCount < 5) {
        i = 1;
        while (i < RemainFighterCount) {
            Put2C(pVram, Char_Remain);
            pVram += 2 * VramStep;
            ++i;
        }
    }
    else {
        Put2C(pVram, Char_Remain);
        pVram += 2 * VramStep;
        Erase2(pVram);
        pVram += 2 * VramStep;
        PrintByteNumber2(Vram + VramRowSize * 10 + 34 * VramStep, RemainFighterCount - 1);
        i = 3;
    }
    while (i < 4) {
        Erase2(pVram);
        pVram += 2 * VramStep;
        ++i;
    }
}


void PrintGameOver()
{
    PrintS(Vram + VramRowSize * 12 + 8 * VramStep, "GAME OVER");
}

static const byte TitleBytes[] = {
    //	R
    0x4c, 0x47, 0x45, 0x4b, 
    0x4c, 0x43, 0x48, 0x4f, 
    0x4c, 0x47, 0x4f, 0x42, 
    0x44, 0x41, 0x44, 0x45, 
    //	U
    0x4c, 0x43, 0x40, 0x4f, 
    0x4c, 0x43, 0x40, 0x4f, 
    0x4c, 0x43, 0x40, 0x4f, 
    0x40, 0x45, 0x45, 0x41, 
    //	P
    0x4c, 0x47, 0x45, 0x4b, 
    0x4c, 0x43, 0x40, 0x4f, 
    0x4c, 0x47, 0x45, 0x41, 
    0x44, 0x41, 0x40, 0x40, 
    //	T
    0x44, 0x4d, 0x47, 0x41, 
    0x40, 0x4c, 0x43, 0x40, 
    0x40, 0x4c, 0x43, 0x40, 
    0x40, 0x44, 0x41, 0x40, 
    //	U
    0x4c, 0x43, 0x40, 0x4f, 
    0x4c, 0x43, 0x40, 0x4f, 
    0x4c, 0x43, 0x40, 0x4f, 
    0x40, 0x45, 0x45, 0x41, 
    //	S
    0x48, 0x47, 0x45, 0x4b, 
    0x44, 0x4b, 0x4a, 0x42, 
    0x48, 0x42, 0x40, 0x4f, 
    0x40, 0x45, 0x45, 0x41, 
};

void Title()
{
    ClearScreen(); 
    HideAllSprites();
    PrintStatus();

    {
        constptr<byte> p;
        ptr<byte> pVram;
        pVram = Vram + VramRowSize * 8 + 4 * VramStep;
        p = TitleBytes;
        for (auto i = 0; i < 6; ++i) {
            Put4S(pVram, p);
            pVram += 4 * VramStep;
            p += 16;
        }
    }
    PrintS(Vram + VramRowSize * 19 + VramStep * 9, "PUSH SPACE KEY");
    PrintS(Vram + VramRowSize * 20 + VramStep * 9, "OR ENTER KEY");
    // {
    //     ptr<byte> pVram;
    //     byte c;
    //     pVram = Vram;
    //     c = 0;
    //     repeat (0) {
    //         pVram = Put(pVram, c);
    //         ++c;
    //         if ((c & 0x0f) == 0) {
    //             pVram += VramRowSize - 16 * VramStep;
    //         }
    //     }
    // }
    // {
    //     ptr<byte> pVram;
    //     byte c;
    //     pVram = Vram;
    //     c = Char_Star;
    //     while (c < 150) {
    //         repeat (4) {
    //             Put(pVram, c);
    //             ++c;
    //             pVram += VramStep;
    //         }
    //         pVram += VramRowSize - 4 * VramStep;
    //     }
    // }
}

}