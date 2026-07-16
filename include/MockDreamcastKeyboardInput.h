#pragma once

#include <Arduino.h>

#include "DreamcastKeyboardInput.h"

class MockDreamcastKeyboardInput final : public DreamcastKeyboardInput {
public:
    explicit MockDreamcastKeyboardInput(uint8_t buttonPin);

    void begin() override;
    bool read(DreamcastKeyboardReport& report) override;

private:
    static constexpr uint32_t DEBOUNCE_DELAY_MS = 30;
    static constexpr uint8_t HID_USAGE_A = 0x04;

    uint8_t mButtonPin;

    bool mLastRawPressed = false;
    bool mStablePressed = false;

    uint32_t mLastRawChangeAtMs = 0;
};