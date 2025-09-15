#include "../cate.h"

namespace battlot {

constexpr byte Direction_Right = 0 * 2;
constexpr byte Direction_Left = 1 * 2;
constexpr byte Direction_Down = 2 * 2;
constexpr byte Direction_Up = 3 * 2;

extern const sbyte DirectionBytes[];

extern constptr<sbyte> DirectionPtr(byte direction);

}