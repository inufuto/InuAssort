#pragma once
#include "../cate.h"

namespace neuras {

constexpr byte StageWidth = 32;
constexpr byte StageHeight = 22;

struct CardPosition {
    byte number;
    byte position;
};

struct Stage {
    byte bytes[18];
    byte startPosition;
    byte cardCount;
    const CardPosition* cardPositions;
    byte monsterCount;
    const byte* monsterPositions;
};

extern byte CurrentStage;
extern byte WallMap[];
extern word StageTime;

extern void InitStage();
extern void InitTrying();
extern bool TestMap2(byte x, byte y) ;

}