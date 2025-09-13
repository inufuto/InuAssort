#include "Sound.h"

namespace antiair {

constexpr auto Tempo = 180;
static constexpr auto MaxVolume = Tempo / 5;

void InitSound()
{
    ::Tempo = Tempo;
    SetWave(0, SquareWave);
    SetWave(1, Lead2Wave);
    SetWave(2, SquareWave);
}


void Sound_Hit()
{
    static const uint8_t notes[] = {
        1,F4, 1,G4, 1,A4, 1,B4, 1,C5, 1,D5, 1,E5, 1,F5,
        0
    };
    StartMelody(0, notes);
}

void Sound_Start()
{
    static const uint8_t notes[] = {
        N8,A4, N4,B4, N4,C5, N4,C5, N8,A4,
        N4,D5, N4,D5, N8,C5, N4P,D5,
        N2P,E5, N4,0,
        0
    };
    WaitMelody(1, notes);
}

void Sound_GameOver()
{
    static const uint8_t notes[] = {
        N4,A4,  N8,E4, N8,A4, N8,G4, N8,F4, N8,E4, N8,D4,
        N2P,E4, N4,0,
    };
    WaitMelody(1, notes);
}


void StartBGM()
{
    static const uint8_t notes1[] = {
        N4P,A4, N4P,B4, N2,C5, N4,C5, N4,B4, N4,C5,
        N4P,B4, N4P,G4, N2P,G4, N2,0,
        N4P,A4, N4P,B4, N2,C5, N4,C5, N4,B4, N4,C5,
        N4P,G5, N4P,D5, N2P,D5, N2,0,
        N4P,F5, N4P,E5, N2,F5, N4,F5, N4,E5, N4,F5,
        N4P,E5, N4P,C5, N2P,C5, N2,0,
        
        N8,A4, N8,A4, N8,B4, N4,C5, N4,C5, N8,C5,
        N8,B4, N8,B4, N8,C5, N4,D5, N4,D5, N8,D5,
        N8,C5, N8,C5, N8,D5, N4,E5, N4,E5, N8,E5,
        N8,F5, N4,F5, N4P,E5, N4,0,
        0xff
    };
    static const uint8_t notes2[] = {
        N4,A2, N8,0, N8,A2, N8,0, N8,A2, N8,0, N8,C3S, //3
        N4,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0, N8,D3, //4
        N4,E3, N8,0, N8,E3, N8,0, N8,E3, N8,0, N8,G3S, //5
        N4,A2, N8,0, N8,A2, N8,0, N8,A2, N8,0, N8,A2, //6

        N4,A2, N8,0, N8,A2, N8,0, N8,A2, N8,0, N8,E3, //7
        N4,F3, N8,0, N8,F3, N8,0, N8,F3, N8,0, N8,F3S, //8
        N4,G3, N8,0, N8,G3, N8,0, N8,G3, N8,0, N8,G3, //9
        N4,E3, N8,0, N8,E3, N8,0, N8,E3, N8,0, N8,E3, //10

        N4,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0, N8,A2S, //11
        N4,G3, N8,0, N8,G3, N8,0, N8,G3, N8,0, N8,G3, //12
        N4,C3, N8,0, N8,C3, N8,0, N8,C3, N8,0, N8,C3, //13
        N4,C3, N8,0, N8,C3, N8,0, N8,C3, N8,0, N8,C3, //14
        
        N8,A2, N8,A2, N8,0, N8,A2, N8,0, N8,A2, N8,0, N8,C3S, //15
        N8,D3, N8,D3, N8,0, N8,D3, N8,0, N8,D3, N8,0, N8,G3S, //16
        N8,A2, N8,A2, N8,0, N8,A2, N8,0, N8,A2, N8,0, N8,A2, //17
        N8,F3, N8,F3, N8,0, N4P,E3, N4,0, //18
        0xff
    };
    ::StartBGM(notes1, notes2);
}

}