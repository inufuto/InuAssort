#include "Sound.h"

namespace ruptus {

constexpr auto Tempo = 180;
static constexpr auto MaxVolume = Tempo / 5;

void InitSound()
{
    ::Tempo = Tempo;
    SetWave(0, SquareWave);
    SetWave(1, Lead2Wave);
    SetWave(2, SquareWave);
}


void Sound_Up()
{
    static const uint8_t notes[] = {
        1,C4, 1, C4S, 1,D4, 1,F4, 1,A4, 1,C5, 0
    };
    StartMelody(0, notes);
}

void Sound_Start()
{
    static const uint8_t notes[] = {
        N8,A4, N8,G4, N8,A4, N4,C5, N8,E5, N2,D5,  N8,0, N4,C5, N8,C5, N4,D5,
        0
    };
    WaitMelody(1, notes);
}

void Sound_Clear()
{
    static const uint8_t notes[] = {
        N8,E4, N8,G4, N8,C5, N8,A4, N8,0, N8,A4, N8,0, N8,G4,  N8,0, N8,G4, N8,0, N8,G4, N8,0, N8,G4, N4,A4,
    };
    WaitMelody(1, notes);
}

void Sound_GameOver()
{
    static const uint8_t notes[] = {
        N8,E4, N8,E4, N8,G4, N4,E4, N8,C5, N8,B4, N8,A4,  N8,G4, N8,A4, N8,0, N4,A4, N8,G4, N4,A4,
    };
    WaitMelody(1, notes);
}


void StartBGM()
{
    static const uint8_t notes1[] = {
        N8,A4, N8,A4, N8,C5, N8,A4, N8,C5, N4,A4, N8,0,  N8,G4, N4,G4, N4,G4, N8,G4, N4,A4,
        N8,A4, N8,A4, N8,C5, N8,A4, N8,C5, N4,D5, N8,0,  N8,E5, N4,E5, N4,E5, N8,D5, N4,E5,
        N8,A4, N8,A4, N8,C5, N8,A4, N8,C5, N4,A4, N8,0,  N8,G4, N4,G4, N4,G4, N8,G4, N4,A4,
        N8,A4, N8,A4, N8,C5, N8,A4, N8,C5, N4,D5, N8,0,  N8,E5, N4,E5, N4,E5, N8,D5, N4,E5,
        N8,D5, N8,D5, N8,D5, N4,D5, N8,C5, N4,D5,  N8,D5, N8,D5, N8,D5, N4,D5, N8,C5, N4,D5,
        N8,A4, N8,A4, N8,A4, N4,A4, N8,G4, N4,A4,  N8,A4, N8,A4, N8,A4, N4,A4, N8,G4, N4,A4,
        N8,D5, N8,D5, N8,D5, N4,D5, N8,C5, N4,D5,  N8,D5, N8,D5, N8,D5, N4,D5, N8,C5, N4,D5,
        N8,E5, N8,E5, N4,E5, N8,D5, N4P,E5,  N8,F5, N4,F5, N2+N8,E5,
        0xff
    };
    static const uint8_t notes2[] = {
        N4,F2, N8,0, N8,F2, N8,0, N8,F2, N8,0, N8,F2,  N4,C3, N8,0, N8,C3, N8,0, N8,C3, N8,0, N8,C3,
        N4,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0, N8,D3,  N4,E2, N8,0, N8,E2, N8,0, N8,E2, N8,0, N8,E2,
        N4,F2, N8,0, N8,F2, N8,0, N8,F2, N8,0, N8,F2,  N4,C3, N8,0, N8,C3, N8,0, N8,C3, N8,0, N8,C3,
        N4,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0, N8,D3,  N4,E2, N8,0, N8,E2, N8,0, N8,E2, N8,0, N8,E2,
        N8,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0,  N8,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0,
        N8,A2, N8,0, N8,A2, N8,0, N8,A2, N8,0, N8,A2, N8,0,  N8,A2, N8,0, N8,A2, N8,0, N8,A2, N8,0, N8,A2, N8,0,
        N8,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0,  N8,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0,
        N8,A2, N8,0, N8,A2, N8,0, N8,E2, N8,0, N8,E2, N8,0,  N8,C3, N8,B2, N8,0, N2,A2, N8,0,
        0xff
    };
    ::StartBGM(notes1, notes2);
}

}