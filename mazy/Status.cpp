#include "Status.h"
#include "Vram.h"
#include "Main.h"
#include "Chars.h"
#include "Print.h"
#include "Knife.h"

namespace mazy {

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
    PrintS(Vram + VramRowSize * 0 + WindowWidth * VramStep, "SCORE"); 
    PrintS(Vram + VramRowSize * 4 + WindowWidth * VramStep, "HI-SCORE");
    PrintS(Vram + VramRowSize * 9 + WindowWidth * VramStep, "STAGE");
    PrintByteNumber2(Vram + VramRowSize * 9 + (WindowWidth + 6) * VramStep, CurrentStage + 1);
    PrintS(Vram + VramRowSize * 12 + WindowWidth * VramStep, "TIME");
    {
        constexpr ptr<byte> RemainLeft = Vram + VramRowSize * 22 + (WindowWidth + 1) * VramStep;
        ptr<byte> pVram;
        byte count;
        pVram = RemainLeft;
        for (count = 1; count < RemainCount; ++count) {
            pVram = Put2C(pVram, Char_Man);
        }
    }

    PrintScore();
    PrintTime();
    PrintHeldKnives();
}

void PrintScore()
{
    ptr<byte> pVram;
    
    pVram = PrintNumber5(Vram + VramRowSize * 1 + (WindowWidth + 2) * VramStep, Score);
    PrintC(pVram, '0');

    pVram = PrintNumber5(Vram + VramRowSize * 5 + (WindowWidth + 2) * VramStep, HiScore);
    PrintC(pVram, '0');
}

void PrintTime()
{
    PrintNumber3(Vram + VramRowSize * 12 + (WindowWidth + 5) * VramStep, StageTime);
}

void PrintHeldKnives()
{
    ptr<byte> pVram;
    byte count, i;

    pVram = Vram + VramRowSize * 20 + (WindowWidth + 1) * VramStep;
    i = 0;
    count = HeldKnifeCount;
    while (count != 0) {
        pVram = Put(pVram, Char_Knife_Left);
        ++i;
        --count;
    }
    while (i != 4) {
        pVram = Put(pVram, Char_Space);
        ++i;
    }
}

void PrintGameOver()
{
    PrintS(Vram + VramRowSize * 11 + (WindowWidth - 9) / 2 * VramStep, "GAME OVER");
}

void PrintTimeUp() 
{
    PrintS(Vram + VramRowSize * 11 + (WindowWidth - 7) / 2 * VramStep, "TIME UP");
}

void Title()
{
    ClearScreen(); 
    {
        ptr<byte> pVram;
        byte c;
        pVram = Vram + VramRowSize * 0 + 12 * VramStep;
        c = Char_Title;
        for (auto i = 0; i < 4; ++i) {
            for (auto j = 0; j < 2; ++j) {
                for (auto k = 0; k < 2; ++k) {
                    pVram = Put(pVram, c);
                    ++c;
                }
                pVram += VramRowSize - 2 * VramStep;
            }
            pVram += 2 * VramStep - VramRowSize * 2;
        }
    }
    Put2C(Vram + VramRowSize * 6 + 9 * VramStep, Char_Man);
    Put2C(Vram + VramRowSize * 8 + 9 * VramStep, Char_Chaser);
    Put2C(Vram + VramRowSize * 10 + 9 * VramStep, Char_Disturber);
    Put2C(Vram + VramRowSize * 12 + 9 * VramStep, Char_Goal);
    
    PrintStatus(); 
    PrintS(Vram + VramRowSize * 3 + 8 * VramStep, "--- CHARACTER ---");
    PrintS(Vram + VramRowSize * 6 + 14 * VramStep, "MAN");
    PrintS(Vram + VramRowSize * 8 + 14 * VramStep, "CHASER");
    PrintS(Vram + VramRowSize * 10 + 14 * VramStep, "DISTURBER");
    PrintS(Vram + VramRowSize * 12 + 14 * VramStep, "EXIT");

    PrintS(Vram + VramRowSize * 20 + (WindowWidth - 14) / 2 * VramStep, "PUSH SPACE KEY");
    // {
    //     byte c;
    //     ptr<byte> v;
    //     v = Vram+VramRowSize*8;
    //     c = 0;
    //     repeat (16) {
    //         repeat (16) {
    //             v = Put(v, c);
    //             ++c;
    //         }
    //         v += VramRowSize - 16 * VramStep;
    //     }
    // }
}

}