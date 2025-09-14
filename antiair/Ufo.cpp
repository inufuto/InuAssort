#include "Ufo.h"
#include "Vram.h"
#include "Movable.h"
#include "CopyMemory.h"
#include "Chars.h"
#include "Bang.h"
#include "Sound.h"
#include "Block.h"
#include "Math.h"
#include "Status.h"

namespace antiair {

constexpr byte UnitWidth = 4;
constexpr byte RowHeight = 3;
constexpr byte Top = WindowTop;

constexpr byte Ufo_TypeMask = 0x03;
constexpr byte Ufo_Time = 0x04;
constexpr byte Ufo_TimeMask = 0x1c;

static const byte Points[] = { 10, 4, 6 };

UfoRow UfoRows[RowCount];
byte UfoCount;
byte UfoRowCenterX;
byte UfoRowCenterXd;
bool UfoMoved;
static sbyte UfoDirection;
static byte LeftSpace, RightEnd;

static void Update()
{
    byte min, max;
    UfoCount = 0;
    RightEnd = 0; 
    LeftSpace = UnitWidth * ColumnCount;
    for (auto pRow = UfoRows; pRow < UfoRows + RowCount; ++pRow) {
        byte count, x;
        ptr<byte> pColumn;
        count = 0;
        x = 0; 
        pColumn = pRow->columns;
        for (auto i = 0; i < ColumnCount; ++i) {
            byte b;
            b = *pColumn; ++pColumn;
            if (b != 0) {
                ++count;
                if (x < LeftSpace) {
                    LeftSpace = x;
                }
                if (x > RightEnd) {
                    RightEnd = x;
                }
            }
            x += UnitWidth;
        }
        pRow->memberCount = count;
        UfoCount += count;
    }
    RightEnd += UnitWidth;
}


void InitUfos()
{
    UfoCount = 0;
    auto pSource = pStage->bytes;
    for (auto pRow = UfoRows; pRow < UfoRows + RowCount; ++pRow) {
        ptr<byte> pDestination;
        pDestination = pRow->columns;
        for (auto i = 0; i < SourceByteCount / RowCount; ++i) {
            byte source;
            source = *pSource; ++pSource;
            for (auto j = 0; j < 4; ++j) {
                *pDestination = source & 3; ++pDestination;
                source >>= 2;
            }
        }
    }
    UfoMoved = false;
}


void ResetUfos()
{
    UfoDirection = 1;
    UfoRowCenterX = 0;
    UfoRowCenterXd = 0;
    Update();
}

void DrawUfos(ptr<byte> pVram)
{
	static const byte CharsO30[] = {
		// O30
		Char_UfoOS00, Char_UfoOS01, Char_Space, Char_UfoO3S3, 
	};
	static const byte CharsO74[] = {
		// O74
		Char_UfoOS40, Char_UfoOS41, Char_Space, Char_UfoO7S3, 
	};
	static const byte CharsOS0[] = {
		// OS0
		Char_UfoOS00, Char_UfoOS01, Char_Space, Char_Space, 
	};
	static const byte CharsOS4[] = {
		// OS4
		Char_UfoOS40, Char_UfoOS41, Char_Space, Char_Space, 
	};
	static const byte CharsO03[] = {
		// O01
		Char_UfoO010, Char_UfoO011, Char_UfoO012, Char_UfoO013, 
		// O12
		Char_UfoO120, Char_UfoO121, Char_UfoO122, Char_UfoO123, 
		// O23
		Char_UfoO230, Char_UfoO231, Char_UfoO232, Char_UfoO233, 
	};
	static const byte CharsO3S[] = {
		// O3S
		Char_Space, Char_Space, Char_Space, Char_UfoO3S3, 
	};
	static const byte CharsO7S[] = {
		// O7S
		Char_Space, Char_Space, Char_Space, Char_UfoO7S3, 
	};
	static const byte CharsA47[] = {
		// A45
		Char_UfoA450, Char_UfoA451, Char_UfoA452, Char_UfoA453, 
		// A56
		Char_UfoA560, Char_UfoA561, Char_UfoA562, Char_UfoA563, 
		// A67
		Char_UfoO670, Char_UfoA671, Char_UfoA672, Char_UfoA673, 
	};
	static const byte CharsB47[] = {
		// B45
		Char_UfoB450, Char_UfoB451, Char_UfoB452, Char_UfoB453, 
		// B56
		Char_UfoB560, Char_UfoB561, Char_UfoB562, Char_UfoB563, 
		// B67
		Char_UfoO670, Char_UfoO671, Char_UfoB672, Char_UfoB673, 
	};
	static const byte CharsC47[] = {
		// C45
		Char_UfoC450, Char_UfoC451, Char_UfoC452, Char_UfoC453, 
		// C56
		Char_UfoC560, Char_UfoC561, Char_UfoC562, Char_UfoC563, 
		// C67
		Char_UfoO670, Char_UfoO671, Char_UfoO672, Char_UfoC673, 
	};
	static const byte CharsO47[] = {
		// O45
		Char_Space, Char_UfoO451, Char_UfoO452, Char_UfoO453, 
		// O56
		Char_Space, Char_Space, Char_Space, Char_Space, 
		// O67
		Char_UfoO670, Char_UfoO671, Char_UfoO672, Char_UfoO673, 
	};
    static const byte* LowerCharses[] = {
        CharsA47,
        CharsB47,
        CharsC47,
    };
    byte leftCoord = 
        UfoRowCenterX + (WindowWidth / 2 - UnitWidth * ColumnCount / 2) 
        + LeftSpace;
    pVram += VramRowSize * Top + (word)leftCoord;
    byte xd = UfoRowCenterXd >> 1;
    for (auto pRow = UfoRows; pRow < UfoRows + RowCount; ++pRow) {
        byte n;
        n = pRow->memberCount;
        if (n != 0) {
            ptr<byte> pColumn, pUpper, pLower;
            byte x, leftType;
            pColumn = pRow->columns;
            pUpper = pVram;
            pLower = pVram + VramRowSize;
            leftType = 0;
            x = 0;
            for (auto i = 0; i < ColumnCount; ++i) {
                byte source;
                source = *pColumn; ++pColumn;
                if (x > RightEnd) break;
                if (x >= LeftSpace) {
                    byte type;
                    type = source & Ufo_TypeMask;
                    if (type != 0) {
                        const byte* pc;
                        if (leftType != 0) {
                            *pUpper = CharsO30[xd];
                            *pLower = CharsO74[xd]; 
                        }
                        else {
                            *pUpper = CharsOS0[xd];
                            *pLower = CharsOS4[xd];
                        }
                        ++pUpper; ++pLower;
                        pc = CharsO03 + xd;
                        for (auto j = 0; j < 3; ++j) {
                            *pUpper = *pc; ++pUpper;
                            pc += CoordRate / 2;
                        }
                        if ((source & Ufo_TimeMask) != 0) {
                            pc = CharsO47 + xd;
                        }
                        else {
                            pc = LowerCharses[type - 1] + xd;
                        }
                        for (auto j = 0; j < 3; ++j) {
                            *pLower = *pc; ++pLower;
                            pc += CoordRate / 2;
                        }
                        leftType = type;
                    }
                    else {
                        if (leftType != 0 && UfoRowCenterXd != 0) {
                            *pUpper = CharsO3S[xd];
                            *pLower = CharsO7S[xd]; 
                        }
                        pUpper += UnitWidth;
                        pLower += UnitWidth;
                        leftType = 0;
                    }
                }
                x += UnitWidth;

                // if (leftType != 0 && UfoRowCenterXd != 0) {
                //     *pUpper = Char_Ufo_O3S + xd;
                //     *pLower = Char_Ufo_O7S + xd; 
                // }
            }
        }
        pVram += VramRowSize * 3;
    }
    UfoMoved = false;
}


void MoveUfos()
{
    UfoRowCenterXd = (UfoRowCenterXd + UfoDirection) & CoordMask;
    if (UfoDirection == 1) {
        BackgroundChanged = UfoRowCenterXd == 0;
    }
    else {
        BackgroundChanged = UfoRowCenterXd == CoordMask;
    }
    if (BackgroundChanged) {
        UfoRowCenterX += UfoDirection;
        auto center =
            (UfoRowCenterX + WindowWidth / 2)
            - UnitWidth * ColumnCount / 2;
        if (static_cast<byte>(center + LeftSpace) == 0) {
           UfoDirection = 1;
        }
        else if (static_cast<byte>(center + RightEnd) >= WindowWidth) {
            UfoDirection = -1;
        }
        {
            ptr<UfoRow> pRow;
            byte y;
            pRow = UfoRows;
            y = 0;
            for (auto row = 0; row < RowCount; ++row) {
                ptr<byte> pColumn;
                byte x;
                pColumn = pRow->columns;
                x = 
                    ((UfoRowCenterX + (WindowWidth / 2 - UnitWidth * ColumnCount / 2) + 1) << CoordShift)
                    + UfoRowCenterXd;
                for (auto i = 0; i < ColumnCount; ++i) {
                    byte b, type;
                    b = *pColumn;
                    type = b & Ufo_TypeMask;
                    if (type != 0) {
                        static byte clock;
                        if ((b & Ufo_TimeMask) != 0) {
                            b -= Ufo_Time;
                        }
                        else if ((clock & 7) == 0) {
                            byte threshold;
                            threshold = CurrentStage + 2;
                            if (Rnd() < threshold && StartFallingBlock(x, y, type)) {
                                b |= Ufo_TimeMask;
                            }
                        }
                        ++clock;
                        *pColumn = b;
                    }
                    ++pColumn;
                    x += UnitWidth * CoordRate;
                }
                ++pRow;
                y += CoordRate * 3;
            }
        }
    }
    else {
        UfoMoved = true;
    }
}

bool HitUfo(byte bulletX, byte bulletY)
{
    byte y;
    ptr<UfoRow> pRow;
    y = 0;
    for (auto pRow = UfoRows; pRow < UfoRows + RowCount; ++pRow) {
        byte bottom;
        if (bulletY < y + CoordRate * 2 && y < bulletY + CoordRate) {
            byte x;
            byte b;
            ptr<byte> pColumn;
            x = 
                ((UfoRowCenterX + (WindowWidth / 2 - UnitWidth * ColumnCount / 2)) << CoordShift)
                + UfoRowCenterXd;
            pColumn = pRow->columns;
            for (auto i = 0; i < ColumnCount; ++i) {
                b = *pColumn;
                if (b != 0) {
                    if (
                        bulletX < x + (CoordRate * (UnitWidth * 2 - 1)) / 2 &&
                        x + CoordRate / 2 < bulletX + CoordRate * 2
                    ) {
                        byte type, point;
                        type = b & Ufo_TypeMask;
                        if ((b & Ufo_TimeMask) == 0) {
                            StartFallingBlock(x + CoordRate, y, type);
                        }
                        AddScore(Points[type - 1]);
                        StartSmallBang(x + CoordRate * 2, y + CoordRate * 2);
                        Sound_SmallBang();
                        *pColumn = 0;
                        Update();
                        BackgroundChanged = true;
                        return true;
                    }
                }
                ++pColumn;
                x += UnitWidth * CoordRate;
            }
        }
        y += CoordRate * 3;
    }
    return false;
}

}