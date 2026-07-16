#pragma once

#include <Arduino.h>

/**
 * État d'un clavier Dreamcast renvoyé par le bus Maple.
 *
 * Le rapport Dreamcast contient :
 * - un octet de modificateurs ;
 * - un octet d'état des LED ;
 * - jusqu'à six touches HID simultanées.
 */
struct DreamcastKeyboardReport {
    uint8_t modifiers = 0;
    uint8_t ledState = 0;
    uint8_t keys[6] = {0, 0, 0, 0, 0, 0};
};