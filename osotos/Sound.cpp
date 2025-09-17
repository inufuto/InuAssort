#include "Sound.h"

namespace osotos {

constexpr auto Tempo = 160;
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

void Sound_Push()
{
    static const uint8_t notes[] = {
        1,C4, 1, C4S, 1,D4, 1,F4, 1,A4, 1,C5, 0
    };
    StartMelody(0, notes);
}

void Sound_Start()
{
    static const uint8_t notes[] = {
        N8,0, N8,C5, N8,C5, N8,C5, N8,C5, N4,G4, N4,C5,
        N8,C5, N8,D5, N8,C5, N4,D5, N4,E5,
        N1,C5,
        0
    };
    WaitMelody(1, notes);
}

void Sound_Clear() 
{
    static const uint8_t notes[] = {
        N8,C4, N8,E4, N8,G4, N8,D4, N8,F4, N8,A4, N8,E4, N8,G4, N8,B4, N4P,C5,0,
        0
    };
    WaitMelody(1, notes);
}

void Sound_GameOver()
{
    static const uint8_t notes[] = {
        N8,C5, N8,C5, N8,G4, N8,G4, N8,A4, N8,A4, N8,B4, N8,B4,
        N2P,C5, N4,0,
        0
    };
    WaitMelody(1, notes);
}


void StartBGM()
{
    static const uint8_t notes1[] = {
        N8,0, N8,C5, N8,C5, N8,C5, N8,C5, N4,G4, N4,C5,
        N8,C5, N8,D5, N8,C5, N4,D5, N4,E5,
        N8,0, N8,C5, N8,C5, N8,C5, N8,C5, N4,D5, N4,F5,
        N8,F5, N8,E5, N8,C5, N4,C5, N4,D5,
        N8,0, N8,C5, N8,C5, N8,C5, N8,C5, N4,G4, N4,C5,
        N8,C5, N8,D5, N8,C5, N4,D5, N4,E5,
        N4,F5, N4,F5, N4,E5, N4,E5,
        N4,D5, N8,D5, N4,E5, N8,E5, N8,D5, N8,C5,
        N4,C5, N4,C5, N8,D5, N4,D5, N4P,C5, N2P,0,
        0xff
    };
    static const uint8_t notes2[] = {
        N8,C4, N4,0, N4P,E4, N8,G4, N8,0, // 3
        N8,A3, N4,0, N4P,C4, N8,E4, N8,0, // 4
        N8,D4, N4,0, N4P,F3, N8,A3, N8,0, // 5
        N8,G3, N4,0, N4P,B3, N8,D4, N8,0, // 6
        N8,C4, N4,0, N4P,E4, N8,G4, N8,0, // 7
        N8,A3, N4,0, N4P,C4, N8,E4, N8,0, // 8
        N8,F3, N4,0, N4P,A3, N8,C4, N8,0, // 9
        N8,D4, N4,0, N4P,E4, N8,A3, N8,0, // 10
        N8,F3, N4,0, N8,F3, N8,G3, N8,0, N8,B3, N8,D4, // 11
        N8,C4, N4,0, N4P,E4, N8,G4, N8,0, // 12
        0xff
    };
    ::StartBGM(notes1, notes2);
}

}