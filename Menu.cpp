#include <cstring>
#include "Menu.h"
#include "Ntsc.h"
#include "Sound.h"
#include "ScanKeys.h"
#include "Sound.h"
#include "Sprite.h"
#include "Timer.h"
#include "cracky/Main.h"
#include "antiair/Main.h"
#include "neuras/Main.h"
#include "mieyen/Main.h"
#include "lift/Main.h"
#include "cacorm/Main.h"
#include "svellas/Main.h"
#include "bootskell/Main.h"
#include "yewdow/Main.h"
#include "hopman/Main.h"
#include "battlot/Main.h"
#include "ascend/Main.h"
#include "mazy2/Main.h"
#include "osotos/Main.h"
#include "cavit/Main.h"
#include "guntus/Main.h"
#include "aerial/Main.h"
#include "ruptus/Main.h"
#include "impetus/Main.h"
#include "mazy/Main.h"

static const uint8_t PaletteValues[] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00,
	0x00, 0xff, 0x00, 0xff, 0x00, 0xff, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0x00, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x80, 0x00,
	0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0x00,
	0x80, 0x80, 0x80, 0x80, 0x00, 0x80, 0x80, 0x80,
};

constexpr auto Top = 3;
constexpr auto Left = 15;
constexpr auto MenuHeight = 20;

struct MenuItem {
    const char title[10];
    void (*entry)();
};

void Dummy() {}

static int TopIndex;
static int SelectedIndex;

static const MenuItem MenuItems[] = {
    { "MAZY     ", &mazy::Main },
    { "NEURAS   ", &neuras::Main },
    { "RUPTUS   ", &ruptus::Main },
    { "BATTLOT  ", &battlot::Main },
    { "CAVIT    ", &cavit::Main },
    { "IMPETUS  ", &impetus::Main },
    { "BOOTSKELL", &bootskell::Main },
    { "AERIAL   ", &aerial::Main },
    { "LIFT     ", &lift::Main },
    { "ASCEND   ", &ascend::Main },
    { "CACORM   ", &cacorm::Main },
    { "GUNTUS   ", &guntus::Main },
    { "CRACKY   ", &cracky::Main },
    { "HOPMAN   ", &hopman::Main },
    { "YEWDOW   ", &yewdow::Main },
    { "ANTIAIR  ", &antiair::Main },
    { "OSOTOS   ", &osotos::Main },
    { "MIEYEN   ", &mieyen::Main },
    { "MAZY2    ", &mazy2::Main },
    { "SVELLAS  ", &svellas::Main },
};
constexpr auto ItemCount = sizeof(MenuItems) / sizeof(MenuItem);

inline ptr<byte> Put(ptr<byte> pVram, byte c) {
    *pVram++ = c;
    return pVram;
}

inline ptr<byte> PrintC(ptr<byte> pVram, byte c) {
    return Put(pVram, c - 0x20);
}

static ptr<byte> PrintS(ptr<byte> pVram, constptr<char> p)
{
    byte c;
    while ((c = *p) != 0) {
        pVram = PrintC(pVram, c);
        ++p;
    }
    return pVram;
}

static void ShowMenu()
{
    auto pVramRow = Vram + Top * VramRowSize + Left * VramStep;
    auto position = 0;
    for (auto index = TopIndex; index < ItemCount; ++index) {
        if (position >= MenuHeight) break;
        auto pVram = PrintC(pVramRow, index == SelectedIndex ? '>' : ' ');
        PrintS(pVram, MenuItems[index].title);
        pVramRow += VramRowSize * 1;
        ++position;
    }
}

void RunMenu()
{
    constexpr auto WaitFactor = 20;
    Tempo = 120;
    TopIndex = SelectedIndex = 0;
    loop:
    pVramTop = Vram;
    InitializeColors(PaletteValues);
	MakeTileMono(0, AsciiPattern, 0x40, 7);
    memset(Vram, 0, VramWidth * VramHeight * 2);
    PrintS(Vram + Left / 2 * VramStep, "SELECT TITLE AND PUSH SPACE KEY");
    bool repeating = false;
    while (true) {
        ShowMenu();
        while (ScanKeys() != 0 && TimerCount < WaitFactor && !repeating);
        while (true) {
            int newIndex = SelectedIndex;
            auto key = ScanKeys();
            if ((key & Keys_Up) != 0) {
                --newIndex;
                goto move;
            }
            else if ((key & Keys_Down) != 0) {
                ++newIndex;
                move:
                if (newIndex >=0 && newIndex < ItemCount) {
                    SelectedIndex = newIndex;
                    if (SelectedIndex < TopIndex) {
                        TopIndex = SelectedIndex;
                    }
                    if (SelectedIndex - (MenuHeight - 1) > TopIndex) {
                        TopIndex = SelectedIndex - (MenuHeight - 1);
                    }
                    repeating = repeating || TimerCount >= WaitFactor;
                    Sound_Beep();
                    TimerCount = 0;
                    break;
                }
            }
            else if ((key & (Keys_Button0 | Keys_Button1)) != 0) {
                while (ScanKeys() != 0);
                (*MenuItems[SelectedIndex].entry)();
                StopBGM();
                HideAllSprites();
                goto loop;
            }
            repeating = false;
            TimerCount = 0;
        }
    }
}
