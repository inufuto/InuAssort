#include "Menu.h"
#include "Ntsc.h"
#include "Vram.h"
#include "Sound.h"
#include "ScanKeys.h"
#include "Sound.h"
#include "Print.h"
#include "cracky/Main.h"

static const uint8_t PaletteValues[] = {
    0x00, 0x00, 0x00, 0x5f, 0x3f, 0xdf, 0xff, 0x00,
    0x00, 0xdf, 0x9f, 0xdf, 0x00, 0xff, 0x00, 0x00,
    0xff, 0xff, 0xff, 0xff, 0x00, 0xff, 0xff, 0xff,
    0x00, 0x00, 0x00, 0x7f, 0x7f, 0x7f, 0xdf, 0x9f,
    0x00, 0xbf, 0x5f, 0x5f, 0x00, 0x7f, 0x00, 0x00,
    0x8c, 0xea, 0xff, 0xdf, 0x3f, 0xbf, 0xbf, 0xbf,
};

constexpr auto Top = 4;
constexpr auto Left = 10;
constexpr auto MenuHeight = 10;

struct MenuItem {
    const char title[20];
    void (*entry)();
};

void Dummy() {}

static int TopIndex;
static int SelectedIndex;

static const MenuItem MenuItems[] = {
    { "CRACKY   ", &cracky::Main },
    { "ANTIAIR1 ", Dummy },
    { "ANTIAIR2 ", Dummy },
    { "ANTIAIR3 ", Dummy },
    { "ANTIAIR4 ", Dummy },
    { "ANTIAIR5 ", Dummy },
    { "ANTIAIR6 ", Dummy },
    { "ANTIAIR7 ", Dummy },
    { "ANTIAIR8 ", Dummy },
    { "ANTIAIR9 ", Dummy },
    { "ANTIAIR10", Dummy },
    { "ANTIAIR11", Dummy },
    { "ANTIAIR12", Dummy },
    { "ANTIAIR13", Dummy },
    { "ANTIAIR14", Dummy },
    { "ANTIAIR15", Dummy },
    { "ANTIAIR16", Dummy },
    { "ANTIAIR17", Dummy },
};
constexpr auto ItemCount = sizeof(MenuItems) / sizeof(MenuItem);

static void ShowMenu()
{
    auto pVramRow = Vram + Top * VramRowSize + Left * VramStep;
    auto position = 0;
    for (auto index = TopIndex; index < ItemCount; ++index) {
        if (position >= MenuHeight) break;
        auto pVram = PrintC(pVramRow, index == SelectedIndex ? '>' : ' ');
        PrintS(pVram, MenuItems[index].title);
        pVramRow += VramRowSize * 2;
        ++position;
    }
}

void RunMenu()
{
    Tempo = 120;
    TopIndex = SelectedIndex = 0;
    loop:
    InitializeColors(PaletteValues);
	MakeTileMono(0, AsciiPattern, 0x40, 7);
    ClearScreen();
    PrintS(Vram + Left / 2 * VramStep, "SELECT TITLE AND PUSH SPACE KEY");
    while (true) {
        ShowMenu();
        while (ScanKeys() != 0);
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
                    Sound_Beep();
                    break;
                }
            }
            else if ((key & (Keys_Button0 | Keys_Button1)) != 0) {
                while (ScanKeys() != 0);
                (*MenuItems[SelectedIndex].entry)();
            }
        }
    }
}
