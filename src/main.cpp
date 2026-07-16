#include <Arduino.h>
#include <BleKeyboard.h>

#include <cstring>

#include "DreamcastKeyboardReport.h"
#include "MockDreamcastKeyboardInput.h"

namespace {

constexpr uint8_t TEST_BUTTON_PIN = 0;

BleKeyboard bleKeyboard(
    "Dreamcast KB Test",
    "SEG1 Apps",
    100
);

MockDreamcastKeyboardInput keyboardInput(TEST_BUTTON_PIN);

DreamcastKeyboardReport previousReport{};

bool hasPreviousReport = false;
bool previousConnectionState = false;

bool reportsAreEqual(
    const DreamcastKeyboardReport& first,
    const DreamcastKeyboardReport& second
) {
    return first.modifiers == second.modifiers
        && first.ledState == second.ledState
        && std::memcmp(
            first.keys,
            second.keys,
            sizeof(first.keys)
        ) == 0;
}

bool hasPressedKeys(
    const DreamcastKeyboardReport& report
) {
    if (report.modifiers != 0) {
        return true;
    }

    for (const uint8_t key : report.keys) {
        if (key != 0) {
            return true;
        }
    }

    return false;
}

void sendDreamcastReport(
    const DreamcastKeyboardReport& dreamcastReport
) {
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

} // namespace

void setup() {
    Serial.begin(115200);

    keyboardInput.begin();

    Serial.println(
        "Demarrage du pont Dreamcast vers Bluetooth..."
    );

    bleKeyboard.begin();
}

void loop() {
    const bool connected = bleKeyboard.isConnected();

    if (connected != previousConnectionState) {
        Serial.println(
            connected
                ? "Mac connecte"
                : "Mac deconnecte"
        );

        previousConnectionState = connected;

        // Force l'envoi de l'état actuel lors d'une reconnexion.
        hasPreviousReport = false;
    }

    DreamcastKeyboardReport currentReport{};

    if (!keyboardInput.read(currentReport)) {
        delay(5);
        return;
    }

    if (
        connected
        && (
            !hasPreviousReport
            || !reportsAreEqual(
                currentReport,
                previousReport
            )
        )
    ) {
        sendDreamcastReport(currentReport);

        previousReport = currentReport;
        hasPreviousReport = true;

        Serial.println(
            hasPressedKeys(currentReport)
                ? "Rapport : touche enfoncee"
                : "Rapport : toutes les touches relachees"
        );
    }

    delay(5);
}