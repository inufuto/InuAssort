#include "Sound.h"

namespace yewdow {

constexpr auto Tempo = 170;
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

void Sound_Freeze()
{
    static const uint8_t notes[] = {
        1,F5, 1,E5, 1,D5, 1,C5, 1,B4, 1,A4, 1,G4, 1,F4,
        0
    };
    StartMelody(0, notes);
}

void Sound_Start()
{
    static const uint8_t notes[] = {
        N4,C5, N4,C5, N4,G4, N4,G4, N8L,E5, N8R,D5, N8L,E5, N8R+N4,D5,
        N4,D5, N2P,C5, N4,0,
        0
    };
    WaitMelody(1, notes);
}

void Sound_Clear() 
{
    static const uint8_t notes[] = {
        N4,C4, N4,E4, N4+N8L,G4, N4,A4,
        N8R,A4, N8L,G4, N8R,F4, N8L,G4, N8R,G4, N8L,A4, N8R,B4,
        N2P,C5, N4,0,
        0
    };
    WaitMelody(1, notes);
}

void Sound_GameOver()
{
    static const uint8_t notes[] = {
        N8L,C5, N8R,C5, N8L,B4, N8R,B4, N8L,A4, N8R,A4, N8L,G4, N8R,E4,
        N8L,G4, N8R,G4, N8L,A4, N8R,B4, N2,C5,
        0
    };
    WaitMelody(1, notes);
}


void StartBGM()
{
    static const uint8_t notes1[] = {
        N4,C5, N4,C5, N4,G4, N4,G4, N8L,E5, N8R,D5, N8L,E5, N2,D5, N8R,0, // 3-5
        N4,E5, N4,G5, N8L,D5, N8R,C5, N8L,D5, N1,E5, N8R,0, // 5-6
        N4,F5, N4,F5, N4,E5, N4,E5, N8L,D5, N8R,D5, N8L,D5, N2,E5, N8R,0, // 7-8
        N4,F5, N4,F5, N4,E5, N4,E5, N8L,G5, N8R,G5, N8L,G5, N2,D5, N8R,0, // 9-10
        
        N4,C5, N4,C5, N4,G4, N4,G4, N8L,E5, N8R,D5, N8L,E5, N2,D5, N8R,0, // 11-12
        N4,E5, N4,G5, N8L,D5, N8R,C5, N8L,D5, N1,E5, N8R,0, // 13-14
        N4,F5, N4,F5, N4,E5, N4,E5, N8L,G5, N8R,G5, N8L,G5, N8R+N4,E5, N4,D5, // 15-16
        N4,C5, N4,G4, N8L,C5, N4,D5, N1,C5, N8R,0, // 17-18
        0xff
    };
    static const uint8_t notes2[] = {
        N8L,C4, N8R,0, N8L,C4, N8R,0, N4,C4, N8L,0, N8R,C4, // 19
        N8L,0, N8R,C4, N8L,0, N8R,C4, N8L,C4, N8R,D4, N8L,C4, N8R,D4S, // 20
        N8L,E4, N8R,B3, N8L,E4, N8R,0, N4,E4, N8L,0, N4,A3, // 21-
        N8R,A3, N8L,0, N8R,A3, N8L,A3, N8R,0, N8L,A3, N8R,0, // 22
        N8L,F3, N8R,C4, N8L,F3, N8R,0, N4,F3, N8L,0, N4,D4, // 23-
        N8R,D4, N8L,0, N8R,D4, N8L,D4, N8R,0, N8L,D4, N8R,0, // 24
        N8L,F3, N8R,0, N8L,F3, N8R,0, N4,F3, N8L,0, N4,G3, // 25-
        N8R,G3, N8L,0, N8R,D4, N8L,G3, N8R,D4, N8L,G3, N8R,0, // 26
        N8L,C4, N8R,0, N8L,C4, N8R,0, N4,C4, N8L,0, N8R,C4, // 27
        N8L,0, N8R,C4, N8L,0, N8R,C4, N8L,C4, N8R,D4, N8L,C4, N8R,D4S, // 28
        N8L,E4, N8R,B3, N8L,E4, N8R,0, N4,E4, N8L,0, N4,A3, // 29-
        N8R,A3, N8L,0, N8R,E3, N8L,A3, N8R,E3, N8L,A3, N8R,0, // 30
        N8L,F3, N8R,0, N8L,F3, N8R,0, N4,F3, N8L,0, N4,E3, // 31-
        N8R,E3, N8L,0, N8R,E3, N8L,E3, N8R,0, N8L,E3, N8R,0, // 32
        N8L,C4, N8R,0, N8L,C4, N8R,0, N4,G3, N8L,0, N4,C4, // 33-
        N8R,C4, N8L,0, N8R,C4, N8L,C4, N8R,0, N8L,C4, N8R,0, // 34
        0xff
    };
    ::StartBGM(notes1, notes2);
}

}