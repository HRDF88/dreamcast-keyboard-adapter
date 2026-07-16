#include "MapleKeyboardDecoder.h"

DreamcastKeyboardReport MapleKeyboardDecoder::decode(
    const uint32_t firstConditionWord,
    const uint32_t secondConditionWord
) {
    DreamcastKeyboardReport report{};

    report.modifiers = static_cast<uint8_t>(
        (firstConditionWord >> 24) & 0xFF
    );

    report.ledState = static_cast<uint8_t>(
        (firstConditionWord >> 16) & 0xFF
    );

    report.keys[0] = static_cast<uint8_t>(
        (firstConditionWord >> 8) & 0xFF
    );

    report.keys[1] = static_cast<uint8_t>(
        firstConditionWord & 0xFF
    );

    report.keys[2] = static_cast<uint8_t>(
        (secondConditionWord >> 24) & 0xFF
    );

    report.keys[3] = static_cast<uint8_t>(
        (secondConditionWord >> 16) & 0xFF
    );

    report.keys[4] = static_cast<uint8_t>(
        (secondConditionWord >> 8) & 0xFF
    );

    report.keys[5] = static_cast<uint8_t>(
        secondConditionWord & 0xFF
    );

    return report;
}