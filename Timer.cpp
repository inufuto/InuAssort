#include <stdint.h>
#include <tusb.h>
#include "Timer.h"

uint8_t TimerCount;

void WaitTimer(uint8_t t)
{
    while (TimerCount < t) {
        tuh_task();
    }
    TimerCount = 0;
}
