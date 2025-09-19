#include "Main.h"
#include "ScanKeys.h"
#include "Man.h"
#include "Knife.h"
#include "Monster.h"
#include "Status.h"
#include "Vram.h"
#include "Sound.h"
#include "Map.h"
#include "../Timer.h"

namespace mazy {

word Score;
word HiScore;
byte RemainCount;
byte TimeRate;
byte CurrentStage;
word StageTime;
bool StageClear;

static byte clock;

static byte TimeCount;
// extern byte PrevKey;

constexpr byte BonusRate = 3;

void Main()
{
    InitVram();
    InitSound();

    byte key;
    HiScore = 0;
    Score = 0;
    CurrentStage = 0;
    RemainCount = 3;
    StageTime = 0;
    HeldKnifeCount = 0;
title:
    Title();
    do {
        if (ScanStop()) return;
        key = ScanKeys();
    } while ((key & (Keys_Button0 | Keys_Button1)) == 0);

// StartGame
    Score = 0;
    if ((key & Keys_Button1) == 0) {
        CurrentStage = 0;
    }
    RemainCount = 3;

    while (true) {
        try_:
        ClearScreen();
        ManLost = false;
        clock = 0;
        BaseX = 0;
        BaseY = 0;
        StageClear = false;
        InitMap();
        DrawAll();
        PrintStatus();
        Sound_Start();
        StartBGM();
        do {
            if (ScanStop()) return;
            MoveKnives();
            MoveMan();
            MoveMonsters();
            MoveKnives();

            DrawAll();
            WaitTimer(6);
            ++clock;
            if (clock >= TimeRate) {
                clock = 0;
                --StageTime;
                PrintTime();
                if (StageTime == 0) {
                    StopBGM();
                    PrintTimeUp();
                    goto lose;
                }
            }

            if (ManLost) {
                StopBGM();
                lose:
                EndMan();
                --RemainCount;
                if (RemainCount != 0)  goto try_;
                PrintGameOver();
                Sound_GameOver();
                goto title;
            }
        } while (!StageClear);
        StopBGM();
        DrawMan();
        Sound_Clear();
        while (StageTime != 0) {
            AddScore(1);
            --StageTime;
            PrintTime();
            Sound_Beep();
            WaitTimer(1);
        }
        ++CurrentStage;
    };
}


void AddScore(word pts) 
{
    Score += pts;
    if (Score > HiScore) {
        HiScore = Score;
    }
    PrintScore();
}


void DrawAll()
{
    MapToVram();
    DrawGoal();
    DrawMan();
    DrawMonsters();
    DrawKnives();
    SwitchPage();
}

}