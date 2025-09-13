#include "Stages.h"
#include "Vram.h"
#include "Math.h"
#include "Status.h"
#include "Sprite.h"
#include "Cannon.h"
#include "Bullet.h"
#include "Ufo.h"
#include "Bang.h"
#include "Block.h"

namespace antiair {

const Stage* pStage;

void InitPlaying()
{
    RndIndex = 0;
    ClearScreen();
    PrintStatus();
    InitBullets();
    InitCannon();
    InitBlocks();
    InitBangs();
    ResetUfos();
    // UpdateSprites();
    BackgroundChanged = true;
}

void InitStage()
{
    {
        auto p = Stages;
        auto i = 0;
        auto j = 0;
        while (i < CurrentStage) {
            ++p;
            ++i;
            ++j;
            if (j >= StageCount) {
                p = Stages;
                j = 0;
            }
        }
        pStage = p;
    }
    InitUfos();
    ResetUfos();
}

}