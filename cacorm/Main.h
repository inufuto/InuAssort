#pragma once
#include "../cate.h"

namespace cacorm {

extern word Score;
extern word HiScore;
extern byte RemainCount;
extern byte CurrentStage;
extern byte StageTime;

extern void Main();
extern void AddScore(word pts);

}