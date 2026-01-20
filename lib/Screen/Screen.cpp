#include "Screen.hpp"


Screen::Screen(int8_t cs, int8_t dc, int8_t rst) : tft(cs, dc, rst) {}

void Screen::setup() {
    tft.initR(INITR_BLACKTAB);
    tft.setRotation(1);
    tft.fillScreen(ST77XX_BLACK);

    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(5, 5);
    tft.println("MORSE TRANSLATOR");
    tft.drawFastHLine(0, 15, 160, ST77XX_WHITE);

    showMorse("");
}

void Screen::showMorse(const String &morse) {
    // Clear the specific area for Morse display to prevent character overlapping
    tft.fillRect(0, 20, 160, 15, ST77XX_BLACK);
    tft.setCursor(5, 20);
    tft.setTextColor(ST77XX_CYAN);
    tft.setTextSize(1);
    tft.print("Morse: ");
    tft.print(morse);
}

bool Screen::lineFits(const String &line) {
    int16_t x1, y1;
    uint16_t w, h;
    // Compute the bounding box of the text
    tft.getTextBounds(line, X, 0, &x1, &y1, &w, &h);
    return w <= WIDTH;
}

void Screen::pushLine(const String &line) {
    if (line.isEmpty()) return;

    if (lineCount < MAX_LINES) {
        // Add to history if there is still vertical space
        lines[lineCount++] = line;
    } else {
        // Scroll: Shift all existing lines up by one to make room at the bottom
        for (int i = 1; i < MAX_LINES; i++)
            lines[i - 1] = lines[i];
        lines[MAX_LINES - 1] = line;
    }
}

void Screen::pushChar(const char c) {
    // Handle manual line breaks
    if (c == '\n') {
        pushLine(buildLine);
        buildLine = "";
        redraw(true); // Full redraw needed because history changed
        return;
    }

    // Check if the character exceeds screen width (Automatic Word Wrap)
    if (!lineFits(buildLine + c)) {
        pushLine(buildLine);
        buildLine = String(c);
        // Added a line or scrolled: Refresh the entire text area
        redraw(true);
    } else {
        buildLine += c;
        // Optimization: Only redraw the current active line
        redraw(false);
    }
}

void Screen::redraw(const bool fullRedraw) {
    const uint8_t currentLineY = Y + (lineCount * LINE_H);

    if (fullRedraw) {
        // Clear the entire text history area and redraw all stored lines
        tft.fillRect(0, Y, 160, HEIGHT, ST77XX_BLACK);
        tft.setTextColor(ST77XX_WHITE);
        tft.setTextSize(1);

        uint8_t y = Y;
        for (int i = 0; i < lineCount; i++) {
            tft.setCursor(X, y);
            tft.print(lines[i]);
            y += LINE_H;
        }
    } else {
        // Partial Update: Only clear the area where the current line is being typed
        tft.fillRect(0, currentLineY, 160, LINE_H, ST77XX_BLACK);
    }

    // Print the line currently being built at the bottom
    if (!buildLine.isEmpty()) {
        tft.setCursor(X, currentLineY);
        tft.setTextColor(ST77XX_WHITE);
        tft.setTextSize(1);
        tft.print(buildLine);
    }
}