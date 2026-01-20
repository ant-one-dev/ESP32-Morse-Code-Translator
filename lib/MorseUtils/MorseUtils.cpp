#include "MorseUtils.hpp"

namespace MorseTranslator {

    /** @brief Single global tree instance */
    char tree[TREE_SIZE] = {};


    void insert(const char c, const char* code) {
        int index = 1; // root (0 unused)

        while (*code) {
            if (*code == '.') {
                index = index * 2;
            } else if (*code == '-') {
                index = index * 2 + 1;
            } else {
                return; // invalid symbol
            }

            if (index >= TREE_SIZE) return; // bounds protection

            ++code;
        }

        tree[index] = c;
    }

    void setup() {

        // Letters
        insert('E', ".");     insert('T', "-");
        insert('I', "..");    insert('A', ".-");    insert('N', "-.");    insert('M', "--");
        insert('S', "...");   insert('U', "..-");   insert('R', ".-.");   insert('W', ".--");
        insert('D', "-..");   insert('K', "-.-");   insert('G', "--.");   insert('O', "---");
        insert('H', "....");  insert('V', "...-");  insert('F', "..-.");  insert('L', ".-..");
        insert('P', ".--.");  insert('J', ".---");  insert('B', "-...");
        insert('X', "-..-");  insert('C', "-.-.");  insert('Y', "-.--");
        insert('Q', "--.-");  insert('Z', "--..");

        // Digits
        insert('5', "....."); insert('4', "....-"); insert('3', "...--");
        insert('2', "..---"); insert('1', ".----"); insert('6', "-....");
        insert('7', "--..."); insert('8', "---.."); insert('9', "----.");
        insert('0', "-----");

        // Punctuation
        insert('\n', ".-.-");
        insert('.', ".-.-.-");
        insert(',', "--..--");
        insert('?', "..--..");
        insert('!', "-.-.--");
        insert('\'', ".----.");
    }

    char toChar(const String& morse) {
        static bool initialized = false;

        if (!initialized) {
            setup();
            initialized = true;
        }

        int index = 1;

        for (const char c : morse) {
            if (c == '.') {
                index = index * 2;
            } else if (c == '-') {
                index = index * 2 + 1;
            } else {
                return '?'; // invalid symbol
            }

            if (index >= TREE_SIZE) return '?'; // out-of-bounds
        }

        return (tree[index] != '\0') ? tree[index] : '?';
    }

} // namespace MorseTranslator
