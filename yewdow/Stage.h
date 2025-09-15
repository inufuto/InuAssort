#include "../cate.h"

namespace yewdow {

constexpr byte MapWidth = 16;
constexpr byte MapHeight = 11;
constexpr byte MapWidthPerByte = 8 / 4;
constexpr byte MaxItemCount = 8;

constexpr byte StageWidth = MapWidth * 2;
constexpr byte StageHeight = MapHeight * 2;

constexpr byte Cell_Space = 0x0;
constexpr byte Cell_Wall = 0x1;
constexpr byte Cell_Rock = 0x2;
constexpr byte Cell_Arrow = 0x4;
constexpr byte Cell_Item = 0x8;
constexpr byte Cell_NullArrow = 0xc;

struct Stage {
    byte start;
    byte items[MaxItemCount];
    byte carCount;
    constptr<byte> pCars;
    byte monsterCount;
    constptr<byte> pMonsters;
    byte bytes[MapWidth / MapWidthPerByte * MapHeight];
};
extern const Stage Stages[];
extern constptr<Stage> pStage;
extern byte CellMap[];

extern void InitStage();
extern void InitTrying();
extern bool CanMoveTo(byte x, byte y);
extern void EraseCell(byte x, byte y);

extern byte GetCell(byte x, byte y);
extern void SetCell(byte x, byte y, byte cell);

}