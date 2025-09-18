#include "Main.h"
#include "ScanKeys.h"
#include "Stage.h"
#include "Vram.h"
#include "Sprite.h"
#include "Fort.h"
#include "Fighter.h"
#include "Barrier.h"
#include "Star.h"
#include "Enemy.h"
#include "FighterBullet.h"
#include "EnemyBullet.h"
#include "Status.h"
#include "Bang.h"
#include "Item.h"
#include "Sound.h"
#include "Rader.h"
#include "../Timer.h"

namespace ruptus {

word Score;
word HiScore;
byte RemainFighterCount;
byte Clock;

void Main()
{
    InitVram();
    InitSound();

    byte key;

    HiScore = 0;
    Score = 0;
    CurrentStage = 0;
    RemainFighterCount = 3;
    title:
    Title();
    do {
        if (ScanStop()) return;
        key = ScanKeys();
    } while ((key & (Keys_Button0 | Keys_Button1)) == 0);

    play:
    Score = 0;
    if ((key & Keys_Button1) == 0) {
        CurrentStage = 0;
    }
    RemainFighterCount = 3;
    stage:
    InitStage();
    try_:
    InitTrying();
    ClearScreen();
    PrintStatus();
    DrawAll();
    DrawFortsOnRader();
    DrawFighterOnRader();
    Sound_Start();
    StartBGM();
    Clock = 0;
    do {
        if (ScanStop()) return;
        UpdateBangs();
        ControlFighter();
        if ((Clock & 3) == 0) {
            MoveFighter();
            MoveEnemy();
            StartEnemy();
        }
        MoveFighterBullets();
        MoveEnemyBullets();
        DrawItem();
        if (FighterDyingCount == 0) {
            StopBGM();
            lose:
            --RemainFighterCount;
            if (RemainFighterCount != 0)  goto try_;
            PrintGameOver();
            Sound_GameOver();
            goto title;
        }
        if ((Clock & 1) == 0) {
            DrawAll();
            WaitTimer(2);
        }
        ++Clock;
    } while (FortCount > 0);
    StopBGM();
    Sound_Clear();
    PrintStatus();
    ++CurrentStage;
    goto stage;
}

void AddScore(word pts) 
{
    Score += pts;
    if (Score > HiScore) {
        HiScore = Score;
    }
    PrintScore();
}

}