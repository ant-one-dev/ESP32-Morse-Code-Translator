/**
 * @file Screen.hpp
 * @brief Manages text rendering and line buffering for an ST7735 TFT display.
 */

#ifndef SCREEN_HPP
#define SCREEN_HPP

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

/**
 * @class Screen
 * @brief Wrapper around the Adafruit_ST7735 library to handle text scrolling
 *        and Morse code display.
 *
 * This class maintains a buffer of text lines and manages how they are rendered
 * inside a defined screen region, providing automatic line handling and scrolling.
 */
class Screen {
public:
    /**
     * @brief Construct a new Screen object.
     *
     * @param cs  Chip select pin.
     * @param dc  Data/command pin.
     * @param rst Reset pin.
     */
    explicit Screen(int8_t cs, int8_t dc, int8_t rst);

    /**
     * @brief Initialize the display hardware and configure the initial state.
     */
    void setup();

    /**
     * @brief Display a Morse code string (dots and dashes) on the dedicated UI area.
     *
     * @param morse String containing the Morse symbols.
     */
    void showMorse(const String& morse);

    /**
     * @brief Append a single character to the current line being built.
     *
     * @param c Character to append.
     */
    void pushChar(char c);

    /**
     * @brief Redraw the text area.
     *
     * @param fullRedraw If true, clears the entire text area before drawing.
     *                   If false, performs an incremental update.
     */
    void redraw(bool fullRedraw);

private:
    Adafruit_ST7735 tft; /**< Underlying TFT display driver. */

    /** Text rendering area configuration (in pixels). */
    static constexpr uint8_t X         = 5;   /**< X coordinate of the text area. */
    static constexpr uint8_t Y         = 45;  /**< Y coordinate of the text area. */
    static constexpr uint8_t WIDTH     = 150; /**< Width of the text area. */
    static constexpr uint8_t HEIGHT    = 80;  /**< Height of the text area. */
    static constexpr uint8_t LINE_H    = 8;   /**< Height of a single text line. */
    static constexpr uint8_t MAX_LINES = 9;   /**< Maximum number of buffered lines. */

    String lines[MAX_LINES]; /**< Buffer storing completed lines. */
    String buildLine;        /**< Line currently being constructed. */
    int8_t lineCount = 0;    /**< Number of valid lines in the buffer. */

    /**
     * @brief Push a completed line into the buffer and handle scrolling if needed.
     *
     * @param line Line to add.
     */
    void pushLine(const String& line);

    /**
     * @brief Check whether a string fits within the text area width.
     *
     * @param line String to measure.
     * @return true if the string fits within WIDTH, false otherwise.
     */
    bool lineFits(const String& line);
};

#endif // SCREEN_HPP
