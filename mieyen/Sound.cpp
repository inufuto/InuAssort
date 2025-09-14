#include "Sound.h"

namespace mieyen {

constexpr auto Tempo = 180;
static constexpr auto MaxVolume = Tempo / 5;

void InitSound()
{
    ::Tempo = Tempo;
    SetWave(0, SquareWave);
    SetWave(1, PianoWave);
    SetWave(2, BassWave);
}

void Sound_Hit()
{
    static const uint8_t notes[] = {
        1,F4, 1,G4, 1,A4, 1,B4, 1,C5, 1,D5, 1,E5, 1,F5,
        0
    };
    StartMelody(0, notes);
}

void Sound_Stole()
{
    static const uint8_t notes[] = {
        1,F5, 1,E5, 1,D5, 1,C5, 1,B4, 1,A4, 1,G4, 1,F4,
        0
    };
    StartMelody(0, notes);
}

void Sound_Bonus()
{
    static const uint8_t notes[] = {
        1,C4, 1, C4S, 1,D4, 1,F4, 1,A4, 1,C5,
        0
    };
    WaitMelody(0, notes);
}

void Sound_Start()
{
    static const uint8_t notes[] = {
        N4,C4, N4,E4, N8,G4, N4,E4, N4,F4,
        N8,F4, N4,A4, N8,C5, N4P,A4,
        N2P,C5, N4,0,
        0
    };
    WaitMelody(1, notes);
}

void Sound_Clear() 
{
    static const uint8_t notes[] = {
        N8,A4, N8,A4, N8,G4, N8,F4, N8,G4, N4,A4, N4,B4,
        N8,B4, N8,A4, N8,G4, N8,A4, N4,B4, N8+N2,C5, N2,0,
        0
    };
    WaitMelody(1, notes);
}

void Sound_GameOver()
{
    static const uint8_t notes[] = {
        N8,C5, N8,F4, N8,A4, N8,E4,  N8,G4, N8,A4, N8,B4, N8,C5,
        N2P,C5, N4,0,
        0
    };
    WaitMelody(1, notes);
}


void StartBGM()
{
    static const uint8_t notes1[] = {
        N4,C4, N4,G4, N8,C4, N4,G4, N4,A4,
        N8,A4, N8,G4, N8,G4, N8,F4, N8,F4, N8,E4, N8,E4,
        N4,D4, N4,D4, N8,D4, N4,E4, N4P,D4,
        N2P,0,

        N4,C4, N4,G4, N8,C4, N4,G4, N4,A4,
        N8,A4, N8,G4, N8,G4, N8,F4, N8,F4, N8,E4, N8,E4,
        N4,F4, N4,F4, N8,F4, N4,A4, N4P,G4,
        N2P,0,

        N8,E4, N8,E4, N8,E4, N4,E4, N8,E4, N4,A4,
        N8,D4, N8,D4, N8,D4, N4,D4, N8,D4, N4,G4,
        N8,0, N8,A4, N8,0, N8,G4, N8,0, N8,F4, N8,0, N8,E4,
        N4,D4, N4,E4, N2,C4,
        0xff
    };
    static const uint8_t notes2[] = {
        N8,C4, N4,0, N4P,E4, N8,G4, N8,0, //3
        N8,A3, N4,0, N4P,C4, N8,E4, N8,0, //4
        N8,D4, N4,0, N4P,F4, N8,A3, N8,0, //5
        N8,G3, N4,0, N4P,B3, N8,D4, N8,0, //6

        N8,C4, N4,0, N4P,E4, N8,G4, N8,0, //7
        N8,A3, N4,0, N4P,C4, N8,E4, N8,0, //8
        N8,F4, N4,0, N8,F4, N8,G3, N4,0, N8,G3, //9
        N8,C4, N4,0, N4P,E4, N8,G4, N8,0, //10

        N8,C4, N4,0, N8,C4, N8,A3, N4,0, N8,A3, //11
        N8,D4, N4,0, N8,D4, N8,G3, N4,0, N8,G3, //12
        N8,0, N8,F3, N8,0, N8,F3, N8,0, N8,G3, N8,0, N8,G3, //13
        N8,C4, N4,0, N4P,E4, N8,G4, N8,0, //14
        0xff
    };
    ::StartBGM(notes1, notes2);
}

}