#include "Sound.h"

namespace battlot {

constexpr auto Tempo = 180;
static constexpr auto MaxVolume = Tempo / 5;

void InitSound()
{
    ::Tempo = Tempo;
    SetWave(0, SquareWave);
    SetWave(1, PianoWave);
    SetWave(2, BassWave);
}

void Sound_Start()
{
    static const uint8_t notes[] = {
        N4,A4, N4,A4, N8,A4, N4,C5, N8,D5,
        N2,E5, N4,0, N4,0,
        0
    };
    WaitMelody(1, notes);
}

void Sound_Clear() 
{
    static const uint8_t notes[] = {
        N8,A4, N8,0, N8,A4, N8,G4, N8,A4, N4,C5, N8,D5, N8,0, N8,C5, N8,0, N4P,A4, N2,0,
        0
    };
    WaitMelody(1, notes);
}

void Sound_GameOver()
{
    static const uint8_t notes[] = {
        N8,A4, N8,E5, N8,D5, N8,C5, N8,D5, N8,C5, N8,B4, N4P,A4,
        N8,0, N4,G4, N8,G4, N4,A4,
        0
    };
    WaitMelody(1, notes);
}


void StartBGM()
{
    static const uint8_t notes1[] = {
        N4,A4, N4,A4, N8,A4, N4,C5, N8,D5,
        N2,E5, N4,0, N8,E5, N8,F5,
        N8P,E5, N8P,D5, N8,C5, N8P,D5, N8P,C5, N8,B4,
        N8P,C5, N8P,B4, N8,A4, N8P,B4, N8P,A4, N8,G4,

        N4,A4, N4,A4, N8,A4, N4,C5, N8,D5,
        N2,E5, N4,0, N8,E5, N8,F5,
        N8P,E5, N8P,D5, N8,C5, N8P,D5, N8P,C5, N8,B4,
        N8P,C5, N8P,B4, N8,A4, N8P,B4, N8P,A4, N8,G4,

        N8,A4, N8,A4, N4,A4, N8,0, N8,G4, N8,0, N8,A4,
        N8,C5, N8,C5, N4,C5, N8,0, N8,B4, N8,0, N8,C5,
        N8,D5, N8,D5, N4,D5, N8,0, N8,C5, N8,0, N8,D5,
        N8P,E5, N8P,D5, N8,C5, N8P,D5, N8P,C5, N8,B4,

        N8,A4, N8,A4, N4,A4, N8,0, N8,G4, N8,0, N8,A4,
        N8,C5, N8,C5, N4,C5, N8,0, N8,B4, N8,0, N8,C5,
        N8,D5, N8,D5, N4,D5, N8,0, N8,C5, N8,0, N8,D5,
        N8P,E5, N8P,D5, N8,C5, N8P,D5, N8P,C5, N8,B4,
        0xff
    };
    static const uint8_t notes2[] = {
        N4,F3, N8,0, N8,F3, N8,0, N8,F3, N8,0, N8,F3,
        N4,C4, N8,0, N8,C4, N8,0, N8,C4, N8, 0, N8,C4,
        N4,D4, N8,0, N8,D4, N8,0, N8,D4, N8,0, N8,D4,
        N8,F3, N8,0, N8,F3, N8,0, N8,G3, N8,0, N8,G3, N8,0,

        N4,F3, N8,0, N8,F3, N8,0, N8,F3, N8,0, N8,F3,
        N4,C4, N8,0, N8,C4, N8,0, N8,C4, N8, 0, N8,C4,
        N4,D4, N8,0, N8,D4, N8,0, N8,D4, N8,0, N8,D4,
        N8,F3, N8,0, N8,F3, N8,0, N8,G3, N8,0, N8,G3, N8,0,

        N4,A3, N8,0, N8,A3, N8,0, N8,A3, N8,0, N8,A3,
        N4,F3, N8,0, N8,F3, N8,0, N8,F3, N8,0, N8,F3,
        N4,D4, N8,0, N8,D4, N8,0, N8,D4, N8,0, N8,D4,
        N8,C4, N8,0, N8,C4, N8,0, N8,B3, N8,0, N8,B3, N8,0,

        N4,A3, N8,0, N8,A3, N8,0, N8,A3, N8,0, N8,A3,
        N4,F3, N8,0, N8,F3, N8,0, N8,F3, N8,0, N8,F3,
        N4,D4, N8,0, N8,D4, N8,0, N8,D4, N8,0, N8,D4,
        N8,C4, N8,0, N8,C4, N8,0, N8,B3, N8,0, N8,B3, N8,0,
        0xff
    };
    ::StartBGM(notes1, notes2);
}

}