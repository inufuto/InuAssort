#include "../cate.h"

namespace bootskell {

constexpr byte MapWidth = 16;
constexpr byte MapHeight = 11;

constexpr byte StageWidth = MapWidth * 2;
constexpr byte StageHeight = MapHeight * 2;

constexpr byte Cell_Mask = 3;
constexpr byte Cell_None = 0;
constexpr byte Cell_Block = 1;
constexpr byte Cell_Wall = 2;

constexpr byte Cell_Man = 4;
constexpr byte Cell_MovingBlock = 5;
constexpr byte Cell_Monster = 6;

struct Stage {
    byte start;
    byte enemyCount;
    constptr<byte> pEnemies;
    byte bytes[MapWidth / 4 * MapHeight];
};

extern constptr<Stage> pStage;

extern void InitStage();
extern void InitTrying();
extern byte GetCell(byte x, byte y);
extern void SetCell(byte x, byte y, byte wall);

}