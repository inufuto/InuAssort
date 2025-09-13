#include "Vram.h"
#include "Sound.h"
#include "ScanKeys.h"
#include "Sound.h"
#include "Print.h"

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
    { "ANTIAIR  ", Dummy },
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
    TopIndex = SelectedIndex = 0;
    loop:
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
        }
    }
}