#include <unity.h>

#include "MapleKeyboardDecoder.h"

void setUp() {
}

void tearDown() {
}

void test_decode_keyboard_condition_words() {
    // Modificateur : Shift gauche
    // LED : Scroll Lock
    // Touches HID : A, B, C, D, E, F
    constexpr uint32_t FIRST_WORD = 0x02040405;
    constexpr uint32_t SECOND_WORD = 0x06070809;

    const DreamcastKeyboardReport report =
        MapleKeyboardDecoder::decode(
            FIRST_WORD,
            SECOND_WORD
        );

    TEST_ASSERT_EQUAL_HEX8(0x02, report.modifiers);
    TEST_ASSERT_EQUAL_HEX8(0x04, report.ledState);

    TEST_ASSERT_EQUAL_HEX8(0x04, report.keys[0]);
    TEST_ASSERT_EQUAL_HEX8(0x05, report.keys[1]);
    TEST_ASSERT_EQUAL_HEX8(0x06, report.keys[2]);
    TEST_ASSERT_EQUAL_HEX8(0x07, report.keys[3]);
    TEST_ASSERT_EQUAL_HEX8(0x08, report.keys[4]);
    TEST_ASSERT_EQUAL_HEX8(0x09, report.keys[5]);
}

int main(int argc, char** argv) {
    UNITY_BEGIN();

    RUN_TEST(test_decode_keyboard_condition_words);

    return UNITY_END();
}