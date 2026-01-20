/**
 * @file MorseUtils.hpp
 * @brief Fast Morse code translator using an implicit binary tree stored in an array.
 *
 * Header-only declarations. The global tree instance is defined in MorseUtils.cpp.
 */

#ifndef MORSEUTILS_HPP
#define MORSEUTILS_HPP


#include <Arduino.h> // for String

namespace MorseTranslator {

    /** @brief Maximum size of the Morse tree (depth 5, 1-based tree) */
    constexpr int TREE_SIZE = 64;

    /** @brief Global Morse tree array (defined in MorseUtils.cpp) */
    extern char tree[TREE_SIZE];


    /**
     * @brief Insert a character into the Morse tree.
     *
     * @param c Character to associate with the Morse code
     * @param code Morse sequence ('.' and '-')
     */
    void insert(char c, const char* code);

    /**
     * @brief Build the Morse tree (letters, digits, punctuation)
     */
    void setup();

    /**
     * @brief Translate a Morse sequence into a character
     *
     * @param morse Morse sequence using '.' and '-'
     * @return Decoded character, or '?' if unknown or invalid
     */
    char toChar(const String& morse);

} // namespace MorseTranslator

#endif // MORSEUTILS_HPP
