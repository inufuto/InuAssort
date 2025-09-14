#include "Sound.h"

namespace neuras {

constexpr auto Tempo = 220;
static constexpr auto MaxVolume = Tempo / 5;

void InitSound()
{
    ::Tempo = Tempo;
    SetWave(0, SquareWave);
    SetWave(1, PianoWave);
    SetWave(2, BassWave);
}


void Sound_Get()
{
    static const uint8_t notes[] = {
        1,A4, 0
    };
    WaitMelody(0, notes);
}

void Sound_Hit()
{
    static const uint8_t notes[] = {
        1,F4, 1,G4, 1,A4, 1,B4, 1,C5, 1,D5, 1,E5, 1,F5,
        0
    };
    WaitMelody(0, notes);
}

void Sound_Miss()
{
    static const uint8_t notes[] = {
        1,F5, 1,E5, 1,D5, 1,C5, 1,B4, 1,A4, 1,G4, 1,F4,
        0
    };
    WaitMelody(0, notes);
}

void Sound_Start()
{
    static const uint8_t notes[] = {
        N8,C4, N8,G4, N8,E4, N8,G4, N2,C5,
        0
    };
    WaitMelody(1, notes);
}

void Sound_Clear() 
{
    static const uint8_t notes[] = {
        N8,C4, N8,E4, N8,G4, N8,D4, N8,F4, N8,A4, N8,E4, N8,G4, N8,B4, N4P,C5,
        0
    };
    WaitMelody(1, notes);
}

void Sound_GameOver()
{
    static const uint8_t notes[] = {
        N8,C5, N8,G4, N8,E4, N8,C5,  N8,B4, N8,G4, N8,E4, N8,B4,  N4,A4, N4,B4,  N2,C5,
        0
    };
    WaitMelody(1, notes);
}


void StartBGM()
{
    static const uint8_t notes1[] = {
        N8,D4, N8,F4, N8,G4,
        N8,A4, N8,A4, N8,A4, N8,A4, N8,A4, N8,A4, N8,A4, N8,A4,
        N8,G4, N8,G4, N8,G4, N8,G4, N8,G4, N8,G4, N8,A4, N8,G4,
        N2,F4, N2,G4, N2+N8,A4,
        N8,D4, N8,F4, N8,G4,
        N8,A4, N8,A4, N8,A4, N8,A4, N8,A4, N8,A4, N8,A4, N8,A4,
        N8,G4, N8,G4, N8,G4, N8,G4, N8,G4, N8,G4, N8,A4, N8,G4,
        N2,F4, N2,G4, N2+N8,F4,
        0xff
    };
    static const uint8_t notes2[] = {
        N4P,0,
        N4P,F3, N4P,F3, N4,F3,
        N4P,C4, N4P,C4, N4,C4,
        N2,F3, N2,G3, N2+N8,A3, N4P,0,
        N4P,A3, N4P,A3, N4,A3,
        N4P,G3, N4P,G3, N4,G3,
        N2,F3, N2,C4, N2+N8,F3,
        0xff
    };
    ::StartBGM(notes1, notes2);
}

}