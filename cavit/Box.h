#include "Fixed.h"

namespace cavit {

constexpr byte Box_Status_None = 0x00;
constexpr byte Box_Status_Exist = 0x01;

extern Fixed Boxes[];
extern byte BoxCount;

extern constptr<byte> InitBoxes(constptr<byte> pStage);
extern void DrawBoxes();

}