#include <stdint.h>
#include <tusb.h>
#include <hid.h>
#include "ScanKeys.h"

static volatile uint8_t LastKeyBits;
static volatile bool Stopped;

struct {
    uint8_t code;
    uint8_t bit;
} const KeyMap[] = {
    { HID_KEY_ENTER, Keys_Button1 },
    { HID_KEY_SPACE, Keys_Button0 },
    { HID_KEY_ARROW_RIGHT, Keys_Right },
    { HID_KEY_ARROW_LEFT, Keys_Left },
    { HID_KEY_ARROW_DOWN, Keys_Down },
    { HID_KEY_ARROW_UP, Keys_Up },
    { 0 }
};

void InitKeys()
{
    LastKeyBits = 0;
    Stopped = false;
    tusb_init();
}

extern "C" {

void tuh_hid_mount_cb(uint8_t dev_addr, uint8_t instance, uint8_t const* desc_report, uint16_t desc_len) {
    tuh_hid_set_protocol(dev_addr, instance, HID_PROTOCOL_BOOT);
    tuh_hid_receive_report(dev_addr, instance);
}

void tuh_hid_report_received_cb(uint8_t dev_addr, uint8_t instance, const uint8_t *report, uint16_t len)
{   
    auto kb_report = reinterpret_cast<hid_keyboard_report_t const*>(report);
    auto bits = 0;
    Stopped = false;
    bool controlKey = kb_report->modifier & (KEYBOARD_MODIFIER_LEFTCTRL | KEYBOARD_MODIFIER_RIGHTCTRL) != 0;
    for (auto i = 0; i < TU_ARRAY_SIZE(kb_report->keycode); ++i) {
        auto pMap = KeyMap;
        while (true) {
            auto code = pMap->code;
            if (code == 0) {
                break;
            }
            if (code == kb_report->keycode[i]) {
                bits |= pMap->bit;
            }
            else if (controlKey && kb_report->keycode[i] == HID_KEY_C) {
                Stopped = true;
            }
            ++pMap;
        }
    }
    LastKeyBits = bits;
    tuh_hid_receive_report(dev_addr, instance);
}

}

uint8_t ScanKeys()
{
    tuh_task();
    return LastKeyBits;
}

bool ScanStop() 
{
    tuh_task();
    return Stopped;
}