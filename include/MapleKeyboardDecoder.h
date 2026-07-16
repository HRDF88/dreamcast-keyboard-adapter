#pragma once

#include <stdint.h>

#include "DreamcastKeyboardReport.h"

/**
 * Transforme les deux mots de condition Maple d'un clavier
 * en rapport clavier exploitable par la sortie HID.
 */
class MapleKeyboardDecoder final {
public:
    static DreamcastKeyboardReport decode(
        uint32_t firstConditionWord,
        uint32_t secondConditionWord
    );
};