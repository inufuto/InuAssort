#include "Sound.h"

namespace aerial {

constexpr auto Tempo = 150;
static constexpr auto MaxVolume = Tempo / 5;

void InitSound()
{
    ::Tempo = Tempo;
    SetWave(0, SquareWave);
    SetWave(1, PianoWave);
    SetWave(2, BassWave);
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
        N4,G4, N8,G4, N8,C5, N8,E5, N4,D5, N8,C5,
        N8P,D5, N16,D5, N8,D5, N8,E5, N4,D5, N4,0,
        0
    };
    WaitMelody(1, notes);
}

void Sound_GameOver()
{
    static const uint8_t notes[] = {
        N8,F5, N8,F5, N8,E5, N8,E5, N8,D5, N8,D5, N8,C5, N8,C5,
        N8,B4, N8,G4, N8,A4, N8,B4, N2,C5,
    };
    WaitMelody(1, notes);
}


void StartBGM()
{
    static const uint8_t notes1[] = {
        N4,G4, N8,G4, N8,C5, N8,E5, N4,D5, N8,C5,
        N8P,D5, N16,D5, N8,D5, N8,E5, N4,D5, N4,0,
        N4,G4, N8,G4, N8,C5, N8,E5, N4,D5, N8,C5,
        N2,D5, N2,0,

        N4,G4, N8,G4, N8,C5, N8,E5, N4,D5, N8,C5,
        N8P,D5, N16,D5, N8,D5, N8,E5, N4,D5, N4,0,
        N4,G4, N8,G4, N8,C5, N8,E5, N4,F5, N8,E5,
        N2,D5, N4,0, N8,D5, N8,E5,

        N8P,F5, N16,F5, N8,F5, N8,E5, N4,F5, N4,0,
        N8P,E5, N16,E5, N8,E5, N8,D5, N4,E5, N4,0,
        N8P,D5, N16,D5, N8,D5, N8,C5, N4,D5, N8,C5, N8,D5,
        N2,E5, N2,0,

        N8P,F5, N16,F5, N8,F5, N8,E5, N4,F5, N4,0,
        N8P,E5, N16,E5, N8,E5, N8,D5, N4,E5, N4,0,
        N8P,D5, N16,D5, N8,D5, N8,E5, N8,F5, N4,E5, N8,D5,
        N2,C5, N2,0,

        0xff
    };
    static const uint8_t notes2[] = {
        // 19
        N8,C4,N8,C4,N8,G3+12,N8,C4, N8,A3,N8,A3,N8,C4,N8,E3+12,
        N8,D4,N8,D4,N8,A3+12,N8,D4, N8,G3,N8,G3,N8,B3,N8,D4,
        N8,C4,N8,C4,N8,E3+12,N8,G3+12, N8,A3,N8,A3,N8,E3+12,N8,A3,
        N8,D4,N8,D4,N8,A3+12,N8,A3+12, N8,G3+12,N8,G3+12,N8,D4+12,N8,D4,
        // 23
        N8,C4,N8,C4,N8,G3+12,N8,C4, N8,A3,N8,A3,N8,E3+12,N8,C4,
        N8,D4,N8,D4,N8,F3+12,N8,A3+12, N8,G3+12,N8,G3+12,N8,B3,N8,D4,
        N8,C4,N8,C4,N8,E3+12,N8,G3+12, N8,F3,N8,F3,N8,C4,N8,F3,
        N8,E3,N8,E3,N8,G3,N8,B3, N8,A3,N8,A3,N8,E3+12,N8,A3,
        // 27
        N8,D4,N8,D4,N8,F3+12,N8,A3+12, N8,G3+12,N8,G3+12,N8,B3,N8,D4,
        N8,C4,N8,C4,N8,E3+12,N8,E3+12,N8,G3+12,N8,G3+12,N8,C4,N8,C4,
        N8,D4,N8,D4,N8,F3+12,N8,F3+12,N8,A3+12,N8,A3+12,N8,D4,N8,D4,
        N8,A3,N8,A3,N8,C4,N8,C4,N8,E3+12,N8,E3+12,N8,C4,N8,E3+12,
        // 31    
        N8,D4,N8,D4,N8,A3+12,N8,D4, N8,G3+12,N8,G3+12,N8,D4,N8,B3,
        N8,C4,N8,C4,N8,E3+12,N8,E3+12,N8,G3+12,N8,G3+12,N8,C4,N8,C4,
        N8,D4,N8,D4,N8,F3+12,N8,A3+12, N8,G3+12,N8,G3+12,N8,B3,N8,D4,
        N8,C4,N8,C4,N8,E3+12,N8,E3+12,N8,G3+12,N8,G3+12,N8,A3+12,N8,G3+12,

        0xff
    };
    ::StartBGM(notes1, notes2);
}

}