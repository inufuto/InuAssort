#include "Line.h"
#include "Chars.h"
#include "Stage.h"
#include "Vram.h"
#include "Movable.h"
#include "Actor.h"
#include "Sound.h"
#include "Sprite.h"
#include "Item.h"
#include "Monster.h"

namespace cacorm {

struct LineCell {
    byte chars[4];
};

static const LineCell Cells[] = {
    {{ Char_Space, Char_Space, Char_Space, Char_Space }}, // none
    {{ Char_Line_Bottom, Char_Space, Char_Line_Top, Char_Space }}, // left
    {{ Char_Space, Char_Line_Bottom, Char_Space, Char_Line_Top }}, // right
    {{ Char_Line_Bottom, Char_Line_Bottom, Char_Line_Top, Char_Line_Top }}, // left right
    {{ Char_Line_Right, Char_Line_Left, Char_Space, Char_Space }}, // top
    {{ Char_Line_RightBottom, Char_Line_Left, Char_Line_Top, Char_Space }}, // top left
    {{ Char_Line_Right, Char_Line_LeftBottom, Char_Space, Char_Line_Top }}, // top right
    {{ Char_Line_RightBottom, Char_Line_LeftBottom, Char_Line_Top, Char_Line_Top }}, // top left right
    {{ Char_Space, Char_Space, Char_Line_Right, Char_Line_Left }}, // bottom
    {{ Char_Line_Bottom, Char_Space, Char_Line_RightTop, Char_Line_Left }}, // bottom left
    {{ Char_Space, Char_Line_Bottom, Char_Line_Right, Char_Line_LeftTop }}, // bottom right
    {{ Char_Line_Bottom, Char_Line_Bottom, Char_Line_RightTop, Char_Line_LeftTop }}, // bottom left right
    {{ Char_Line_Right, Char_Line_Left, Char_Line_Right, Char_Line_Left }}, // bottom top
    {{ Char_Line_RightBottom, Char_Line_Left, Char_Line_RightTop, Char_Line_Left }}, // bottom top left
    {{ Char_Line_Right, Char_Line_LeftBottom, Char_Line_Right, Char_Line_LeftTop }}, // bottom top right
    {{ Char_Line_RightBottom, Char_Line_LeftBottom, Char_Line_RightTop, Char_Line_LeftTop }}, // bottom top left right
};

static const byte LeavingBytes[] = {
    Line_Left, Line_Right, Line_Top, Line_Bottom
};
static const byte EnteringBytes[] = {
    Line_Right, Line_Left, Line_Bottom, Line_Top
};
static const byte MaskBytes[] = {
    static_cast<byte>(~Line_Right), static_cast<byte>(~Line_Left), static_cast<byte>(~Line_Bottom), static_cast<byte>(~Line_Top)
};

byte LineFirstX, LineFirstY;
byte LineLastX, LineLastY;
byte LinePrevX, LinePrevY;

byte SetLineCell(byte x, byte y, byte bits)
{
    ptr<byte> pCell;
    byte old, cell;
    pCell = CellMapPtr(x, y);
    old = *pCell;
    cell = old | bits;
    *pCell = cell;
    Put2SXY(x << 1, (y << 1) + 1, Cells[cell].chars);
    return old;
}


void GrowLeavingLine(byte direction)
{
    SetLineCell(LineLastX, LineLastY, LeavingBytes[direction >> 1]);
}


static byte CellToDirection(byte cell)
{
    byte direction;
    direction = 0;
    for (auto i = 0; i < 4; ++i) {
        if ((cell & 1) != 0) return direction;
        direction += 2;
        cell >>= 1;
    }
    return direction;
}


static byte Trace(byte old, bool erase)
{
    byte x, y, mask, cell;
    ptr<byte> pCell;
    x = LineFirstX;
    y = LineFirstY;
    mask = 0xff;
    do {
        byte direction;
        ptr<byte> pVram;
        pCell = CellMapPtr(x, y);
        cell = *pCell;
        pVram = VramPtr(x << 1, (y << 1) + 1);
        if (erase) {
            *pCell = Cell_Space;
            Erase2(pVram);
        }
        else {
            auto pChar = Cells[cell | old].chars;
            for (auto i = 0; i < 2; ++i) {
                for (auto j = 0; j < 2; ++j) {
                    byte c;
                    c = *pChar;
                    if (c != Char_Space) {
                        c += Char_Line_Red - Char_Line_Normal;
                    }
                    pVram = Put(pVram, c);
                    ++pChar;
                }
                pVram += VramRowSize - 2 * VramStep;
            }
            old = 0;
        }
        cell &= mask;
        direction = CellToDirection(cell);
        auto pElements = DirectionElements + direction;
        x += *pElements;
        ++pElements;
        y += *pElements;
        mask = MaskBytes[direction >> 1];
    } while (x != LineLastX || y != LineLastY);
    return mask;
}


void GrowEnteringLine(byte direction)
{
    byte old;
    {
        auto pElements = DirectionElements + direction;
        LinePrevX = LineLastX;
        LinePrevY = LineLastY;
        LineLastX += *pElements;
        ++pElements;
        LineLastY += *pElements;
    }
    old = SetLineCell(LineLastX, LineLastY, EnteringBytes[direction >> 1]);
    if (old != 0) {
        byte mask, cell;
        ptr<byte> pCell;
        if (LineFirstX != LineLastX || LineFirstY != LineLastY) {
            mask = Trace(0, true);
        }
        else {
            mask = 0xff;
        }
        // DrawAll();
        pCell = CellMapPtr(LineLastX, LineLastY);
        cell = *pCell & mask;
        *pCell = cell; //old & mask;
        LineFirstX = LineLastX;
        LineFirstY = LineLastY;
        Trace(cell, false);
        // DrawAll();
        Sound_Beep();
        EraseItems();
        Trace(0, true);
        // DrawAll();
        LinePrevX = LineLastX;
        LinePrevY = LineLastY;
    }
}


bool IsSurrounded(byte x, byte y)
{
    byte xMod, yMod, topCount, bottomCount;
    ptr<byte> pCell;
    xMod = x & 1;
    yMod = y & 1;
    x >>= 1;
    y >>= 1;
    pCell = CellMapPtr(x, y);
    // if (xMod !=0 && (*pCell & Cell_Line) != 0) {
    //     ++pCell;
    // }
    // if (yMod !=0 && (*pCell & Cell_Line) != 0) {
    //     pCell += MapWidth;
    // }
    topCount = 0;
    bottomCount = 0;
    while (x < MapWidth) {
        byte cell;
        cell = *pCell;
        if ((cell & Line_Top) != 0) {
            ++topCount;
        }
        if ((cell & Line_Bottom) != 0) {
            ++bottomCount;
        }
        ++x;
        ++pCell;
    }
    return (topCount & 1) != 0 && (bottomCount & 1) != 0;
}

}