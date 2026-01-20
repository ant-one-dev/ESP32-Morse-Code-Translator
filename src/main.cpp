#include <Arduino.h>

#include "../lib/MorseUtils/MorseUtils.hpp"
#include "../lib/Screen/Screen.hpp"

/* ===== PINS ===== */
#define TFT_CS     5
#define TFT_DC     21
#define TFT_RST    4
#define PIN_BUZZER 13
#define PIN_BUTTON 14
#define PIN_LED    2

/* ===== TIMINGS ===== */
#define DASH_THRESHOLD 250           // threshold between dot and dash (ms)
#define LETTER_GAP     (DASH_THRESHOLD * 3)  // pause between letters
#define SPACE_GAP      (DASH_THRESHOLD * 7)  // pause between words

/* ===== OBJECTS ===== */
Screen screen(TFT_CS, TFT_DC, TFT_RST); // instance of the Screen class

/* ===== STATE ===== */
unsigned long pressStartTime = 0;
unsigned long releaseTime = 0;
bool isPressed = false;
String currentMorse = "";

/**
 * @brief Display text like a typewriter effect.
 *
 * @param text Text to display
 * @param delayMs Delay between letters (ms)
 */
void typeWriter(const String &text, const unsigned long delayMs = 200) {
    for (unsigned int i = 0; i < text.length(); i++) {
        const char c = text[i];
        screen.pushChar(c);  // push character to screen
        delay(delayMs);
    }
}

/* ===== SETUP ===== */
void setup() {
    Serial.begin(115200);

    pinMode(PIN_BUZZER, OUTPUT);
    pinMode(PIN_LED, OUTPUT);
    pinMode(PIN_BUTTON, INPUT);

    // Initialize Morse tree (single instance)
    MorseTranslator::setup();

    // Initialize screen
    screen.setup();

    // Typewriter test text
    /*
        typeWriter(
            "Lorem ipsum dolor sit amet, consectetur adipiscing elit, "
            "sed do eiusmod tempor incididunt ut labore et dolore magna "
            "aliqua. Ut enim ad minim veniam, quis nostrud exercitation "
            "ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis "
            "aute irure dolor in reprehenderit in voluptate velit esse "
            "cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat "
            "cupidatat non proident, sunt in culpa qui officia deserunt "
            "mollit anim id est laborum.",
            10
        );
    */
}

/* ===== LOOP ===== */
void loop() {
    const int buttonState = digitalRead(PIN_BUTTON);

    // --- BUTTON PRESSED ---
    if (buttonState == LOW && !isPressed) {
        isPressed = true;
        pressStartTime = millis();
        digitalWrite(PIN_LED, HIGH);
        digitalWrite(PIN_BUZZER, HIGH);
    }

    // --- BUTTON RELEASED ---
    if (buttonState == HIGH && isPressed) {
        const unsigned long duration = millis() - pressStartTime;
        isPressed = false;
        digitalWrite(PIN_LED, LOW);
        digitalWrite(PIN_BUZZER, LOW);

        // Debounce: ignore very short presses (<30ms)
        if (duration > 30) {
            currentMorse += (duration < DASH_THRESHOLD) ? "." : "-";
            releaseTime = millis();
            screen.showMorse(currentMorse);
        }
    }

    // --- MORSE DECODING ---
    if (!isPressed) {

        const unsigned long silence = millis() - releaseTime;

        // Letter detected (gap or too long Morse)
        if (!currentMorse.isEmpty() && (silence > LETTER_GAP || currentMorse.length() > 6)) {
            const char letter = MorseTranslator::toChar(currentMorse);
            screen.pushChar(letter);
            currentMorse = "";
            screen.showMorse(currentMorse);
            releaseTime = millis();
        }

        // Word detected (long silence)
        if (silence > SPACE_GAP) {
            screen.pushChar(' '); // push space
            releaseTime = millis();
        }
    }
}
