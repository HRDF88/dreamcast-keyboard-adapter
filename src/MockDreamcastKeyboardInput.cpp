#include "MockDreamcastKeyboardInput.h"

MockDreamcastKeyboardInput::MockDreamcastKeyboardInput(
    const uint8_t buttonPin
) : mButtonPin(buttonPin) {}

void MockDreamcastKeyboardInput::begin() {
    pinMode(mButtonPin, INPUT_PULLUP);

    const bool initiallyPressed =
        digitalRead(mButtonPin) == LOW;

    mLastRawPressed = initiallyPressed;
    mStablePressed = initiallyPressed;
    mLastRawChangeAtMs = millis();
}

bool MockDreamcastKeyboardInput::read(
    DreamcastKeyboardReport& report
) {
    const bool rawPressed =
        digitalRead(mButtonPin) == LOW;

    if (rawPressed != mLastRawPressed) {
        mLastRawPressed = rawPressed;
        mLastRawChangeAtMs = millis();
    }

    if (
        millis() - mLastRawChangeAtMs >= DEBOUNCE_DELAY_MS
        && mStablePressed != mLastRawPressed
    ) {
        mStablePressed = mLastRawPressed;
    }

    report = DreamcastKeyboardReport{};

    if (mStablePressed) {
        report.keys[0] = HID_USAGE_A;
    }

    return true;
}