#pragma once

#include <stdint.h>

struct DreamcastKeyboardReport {
    uint8_t modifiers = 0;
    uint8_t ledState = 0;
    uint8_t keys[6] = {0, 0, 0, 0, 0, 0};
};