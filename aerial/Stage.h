#include "../cate.h"

namespace aerial {

constexpr byte TileWidth = 2;
constexpr byte TileHeight = 2;
constexpr byte MapWidth = 64;
constexpr byte StageWidth = 32;
constexpr byte StageHeight = 22;

struct SkyElement {
    byte x;
    byte bits;
};

struct GroundElement {
    byte x;
    byte type;
};

struct Stage {
    byte bytes[MapWidth / 4];
    byte skyElementCount;
    constptr<SkyElement> pSkyElements;
    byte groundElementCount;
    constptr<GroundElement> pGroundElements;
};

extern byte MinGroundY;
extern byte DotOffset;
extern bool BackgroundChanged;

extern void InitStage();
extern void InitGame();
extern void ScrollBackground();
extern byte GroundY(byte x);
extern void BackgroundToVram();

}