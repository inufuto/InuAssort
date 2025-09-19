#include "../cate.h"

namespace mazy {

constexpr byte MaxMapWidth = 64;
constexpr byte MaxMapHeight = 64;
constexpr byte MapStep = MaxMapWidth / 8;
constexpr auto MapSize = MapStep * MaxMapHeight;

extern byte StageWidth, StageHeight;
extern byte MapWidth, MapHeight;
extern byte BaseX, BaseY;
extern byte GoalX, GoalY;
extern byte Map[MapSize];
extern constptr<byte> pStage;

extern byte ToMapSize(byte a);
extern void InitMap();
extern void DrawGoal();
extern bool CanMove1(byte x, byte y);
extern bool CanMove2(byte x, byte y);

extern void VPut1(sbyte x, sbyte y, byte c);
extern void VPut2(sbyte x, sbyte y, byte c);
extern void MapToVram();

}