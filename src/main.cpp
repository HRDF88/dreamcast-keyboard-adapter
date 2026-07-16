#include <Arduino.h>
#include <BleKeyboard.h>

#include <cstring>

#include "DreamcastKeyboardReport.h"

namespace {

constexpr uint8_t TEST_BUTTON_PIN = 0;

// Code HID brut de la touche A.
// Selon la disposition choisie dans macOS, elle peut produire "a" ou "q".
constexpr uint8_t HID_USAGE_A = 0x04;

BleKeyboard bleKeyboard(
    "Dreamcast KB Test",
    "SEG1 Apps",
    100
);

bool previousButtonPressed = false;
bool previousConnectionState = false;

/**
 * Convertit un rapport Dreamcast en rapport Bluetooth HID.
 *
 * L'octet ledState n'est pas envoyé au Mac :
 * dans un rapport HID sortant, le deuxième octet est réservé et doit rester à 0.
 */
void sendDreamcastReport(const DreamcastKeyboardReport& dreamcastReport) {
    KeyReport hidReport{};

    hidReport.modifiers = dreamcastReport.modifiers;
    hidReport.reserved = 0;

    std::memcpy(
        hidReport.keys,
        dreamcastReport.keys,
        sizeof(hidReport.keys)
    );

    bleKeyboard.sendReport(&hidReport);
}

/**
 * Simule temporairement un rapport provenant du clavier Dreamcast.
 */
DreamcastKeyboardReport createTestReport(bool buttonPressed) {
    DreamcastKeyboardReport report{};

    if (buttonPressed) {
        report.keys[0] = HID_USAGE_A;
    }

    return report;
}

} // namespace

void setup() {
    Serial.begin(115200);

    pinMode(TEST_BUTTON_PIN, INPUT_PULLUP);

    Serial.println("Demarrage du pont Dreamcast vers Bluetooth...");
    bleKeyboard.begin();
}

void loop() {
    const bool connected = bleKeyboard.isConnected();
    const bool buttonPressed =
        digitalRead(TEST_BUTTON_PIN) == LOW;

    if (connected != previousConnectionState) {
        Serial.println(
            connected
                ? "Mac connecte"
                : "Mac deconnecte"
        );

        previousConnectionState = connected;

        if (!connected) {
            previousButtonPressed = false;
        }
    }

    if (!connected) {
        delay(20);
        return;
    }

    if (buttonPressed != previousButtonPressed) {
        const DreamcastKeyboardReport report =
            createTestReport(buttonPressed);

        sendDreamcastReport(report);

        Serial.println(
            buttonPressed
                ? "Touche HID enfoncee"
                : "Touche HID relachee"
        );

        previousButtonPressed = buttonPressed;
    }

    delay(10);
}