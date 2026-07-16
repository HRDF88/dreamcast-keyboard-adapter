#include <Arduino.h>
#include <BleKeyboard.h>

constexpr uint8_t TEST_BUTTON_PIN = 0; // bouton BOOT / GPIO0

BleKeyboard bleKeyboard(
    "Dreamcast KB Test",
    "SEG1 Apps",
    100
);

bool previousConnectionState = false;

void setup() {
    Serial.begin(115200);
    pinMode(TEST_BUTTON_PIN, INPUT_PULLUP);

    Serial.println("Demarrage du clavier Bluetooth...");
    bleKeyboard.begin();
}

void loop() {
    const bool isConnected = bleKeyboard.isConnected();

    if (isConnected && !previousConnectionState) {
        Serial.println("Mac connecte");
    }

    if (!isConnected && previousConnectionState) {
        Serial.println("Mac deconnecte");
    }

    previousConnectionState = isConnected;

    if (isConnected && digitalRead(TEST_BUTTON_PIN) == LOW) {
        delay(40);

        if (digitalRead(TEST_BUTTON_PIN) == LOW) {
            Serial.println("Envoi de Hello Dreamcast");

            bleKeyboard.print("Hello Dreamcast");
            bleKeyboard.write(KEY_RETURN);

            while (digitalRead(TEST_BUTTON_PIN) == LOW) {
                delay(10);
            }
        }
    }

    delay(20);
}