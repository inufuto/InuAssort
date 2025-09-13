#include "pico/stdlib.h"
#include "Ntsc.h"
#include "ScanKeys.h"
#include "Menu.h"
#include "Sound.h"

int main()
{
    InitKeys();
    InitSound();
    InitNtsc();
	RunMenu();
    while (true);
}
