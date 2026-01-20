# 📡 ESP32 Morse Code Translator
![C++ Badge](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=fff&style=for-the-badge)
![Espressif Badge](https://img.shields.io/badge/Espressif-E7352C?logo=espressif&logoColor=fff&style=for-the-badge)
![PlatformIO Badge](https://img.shields.io/badge/PlatformIO-F5822A?logo=platformio&logoColor=fff&style=for-the-badge)
![Adafruit Badge](https://img.shields.io/badge/Adafruit-000?logo=adafruit&logoColor=fff&style=for-the-badge)

Embedded project for the **ESP32** that translates **Morse code into readable text** using a **push button** as input, with:

- **Audio feedback** via a buzzer
- **Real-time display** on an **SPI TFT screen (ST7735)**
- **Configurable timing thresholds** for dot, dash, and gaps

---

## 🎯 Project Goal

Develop a robust embedded system capable of:

- Detecting Morse code signals (dot / dash)
- Measuring press durations and pauses
- Decoding Morse sequences into ASCII characters
- Displaying decoded text in real time on a TFT screen
- Providing synchronized audible feedback for each input

The project demonstrates **real-time signal processing**, **user input handling**, and **embedded graphics**.

---

## 🧠 Features

- Morse code input via **push button**
- Automatic detection of:
  - **Dot (·)**
  - **Dash (–)**
  - **Letter separation**
  - **Word separation**
- Real-time Morse-to-text decoding
- Display of:
  - Current Morse symbols
  - Decoded text output
- **Buzzer feedback** synchronized with button presses
- Software **debouncing** and input filtering
- Configurable **timing thresholds** for flexible speed

---

## 🔧 Hardware Used

| Component       | Model / Reference                                                                           | Quantity |
|-----------------|---------------------------------------------------------------------------------------------|----------|
| Microcontroller | ESP32 Wrover DevKit (used in this project; GPIO assignments may vary on other ESP32 boards) | 1        |
| TFT Display     | ST7735 (SPI)                                                                                | 1        |
| Push Button     | Standard momentary button                                                                   | 1        |
| Buzzer          | Active buzzer                                                                               | 1        |
| Power Supply    | USB-C 5V                                                                                    | 1        |
| Resistor        | 1kΩ                                                                                         | 1        |
| Wires           |                                                                                             | 13       |

---

## 📐 Pinout & System Overview

<img src="docs/wiring.jpeg" alt="drawing" width="400"/>

---

## 🖥️ Technologies & Libraries

- Language: **C++**
- Framework: **Arduino / PlatformIO**
- Communication: **SPI**
- Libraries:
  - [Adafruit ST7735](https://github.com/adafruit/Adafruit-ST7735-Library)
  - [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library)

---

## ⏱️ Morse Decoding Logic

| Element    | Description           | Duration / Threshold          |
|------------|-----------------------|-------------------------------|
| Dot (·)    | Short button press    | Configurable (default 250 ms) |
| Dash (–)   | Long button press     | > Dot threshold               |
| Letter gap | Pause between letters | 3 × Dot duration              |
| Word gap   | Pause between words   | 7 × Dot duration              |

> Timing thresholds can be adjusted in the source code to adapt to different user speeds.

---

## 📝 Morse Code Table

| Char | Code   | Char | Code   | Char | Code   | Char | Code   |
|------|--------|------|--------|------|--------|------|--------|
| A    | .-     | B    | -...   | C    | -.-.   | D    | -..    |
| E    | .      | F    | ..-.   | G    | --.    | H    | ....   |
| I    | ..     | J    | .---   | K    | -.-    | L    | .-..   |
| M    | --     | N    | -.     | O    | ---    | P    | .--.   |
| Q    | --.-   | R    | .-.    | S    | ...    | T    | -      |
| U    | ..-    | V    | ...-   | W    | .--    | X    | -..-   |
| Y    | -.--   | Z    | --..   | 0    | -----  | 1    | .----  |
| 2    | ..---  | 3    | ...--  | 4    | ....-  | 5    | .....  |
| 6    | -....  | 7    | --...  | 8    | ---..  | 9    | ----.  |
| .    | .-.-.- | ,    | --..-- | ?    | ..--.. | !    | -.-.-- |
| \n   | .-.-   | '    | .----. |      |        |      |        |

---

## 🚀 Build & Flash

### PlatformIO

```bash
pio run
pio run -t upload
```

---


## 🔒 Safety & Best Practices

- Avoid pressing buttons too fast to prevent **debounce issues**
- Use **resistors** where necessary to protect GPIOs
- Keep TFT display away from high-voltage lines

---

## 🏆 Credits

- **Hardware inspiration:** Adafruit tutorials
- **Software libraries:** Adafruit ST7735 & GFX libraries
- **Original Morse decoder implementation:** Custom `MorseUtils.hpp/cpp`

