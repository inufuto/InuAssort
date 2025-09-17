#pragma once
#include "../cate.h"

namespace guntus {

struct Formation {
    byte elementCount;
    byte courseIndex;
    byte targets[8];
    byte types[2];
};

struct Stage {
    byte min, max;
    byte rowCount;
    byte formationCount;
    constptr<Formation> pFormation;
};

extern constptr<Stage> pStage;

extern void InitPlaying();
extern void InitStage();

}