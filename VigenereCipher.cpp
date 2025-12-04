#include "VigenereCipher.h"
#include <stdexcept>
#include <random>
#include <algorithm>
#include <sstream>

VigenereCipher::VigenereCipher() : currentKey("") {}

void VigenereCipher::setKey(const std::string& key) {
    if (key.empty()) {
        throw std::invalid_argument("Vigenere key cannot be empty.");
    }
    // Проверяем, что ключ состоит только из букв
    for (char c : key) {
        if (!isalpha(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("Vigenere key must contain only alphabetic characters.");
        }
    }
    currentKey = key;
}

std::string VigenereCipher::generateKey() {
    std::string key;
    const int keyLength = 10; // Генерируем ключ из 10 случайных букв
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 25);

    for (int i = 0; i < keyLength; ++i) {
        key += static_cast<char>('a' + dis(gen));
    }
    return key;
}

char VigenereCipher::transform(char textChar, char keyChar, bool encrypt) {
    // Работаем только с буквами
    if (!isalpha(static_cast<unsigned char>(textChar))) {
        return textChar;
    }

    // Определяем базу и модуль (размер алфавита)
    unsigned char base = 0;
    int N = 0;

    if (textChar >= 'A' && textChar <= 'Z') {
        base = 'A'; N = 26;
    } else if (textChar >= 'a' && textChar <= 'z') {
        base = 'a'; N = 26;
    } else if (static_cast<unsigned char>(textChar) >= 192 && static_cast<unsigned char>(textChar) <= 223) { // Русские заглавные
        base = 192; N = 32;
    } else if (static_cast<unsigned char>(textChar) >= 224 && static_cast<unsigned char>(textChar) <= 255) { // Русские строчные
        base = 224; N = 32;
    } else {
        return textChar; // Неподдерживаемый алфавит
    }

    // Приводим ключ к верхнему регистру для универсальности
    keyChar = toupper(static_cast<unsigned char>(keyChar));
    int keyOffset = keyChar - 'A'; // Предполагаем, что ключ всегда латинский

    int textOffset = static_cast<unsigned char>(textChar) - base;
    int resultOffset;

    if (encrypt) {
        resultOffset = (textOffset + keyOffset) % N;
    } else {
        resultOffset = (textOffset - keyOffset + N) % N;
    }

    return static_cast<char>(base + resultOffset);
}

std::string VigenereCipher::process(const std::string& text, bool encrypt) {
    if (currentKey.empty()) {
        throw std::runtime_error("Key is not set for Vigenere cipher.");
    }
    std::string result = "";
    int keyIndex = 0;
    for (char textChar : text) {
        if (isalpha(static_cast<unsigned char>(textChar))) {
            result += transform(textChar, currentKey[keyIndex % currentKey.length()], encrypt);
            keyIndex++;
        } else {
            result += textChar;
        }
    }
    return result;
}

void VigenereCipher::processStream(std::istream& in, std::ostream& out, bool encrypt) {
    if (currentKey.empty()) {
        throw std::runtime_error("Key is not set for Vigenere cipher.");
    }
    char textChar;
    int keyIndex = 0;
    while (in.get(textChar)) {
        if (isalpha(static_cast<unsigned char>(textChar))) {
            out.put(transform(textChar, currentKey[keyIndex % currentKey.length()], encrypt));
            keyIndex++;
        } else {
            out.put(textChar);
        }
    }
}


std::string VigenereCipher::encrypt(const std::string& text) {
    return process(text, true);
}

std::string VigenereCipher::decrypt(const std::string& text) {
    return process(text, false);
}

void VigenereCipher::encrypt(std::istream& in, std::ostream& out) {
    processStream(in, out, true);
}

void VigenereCipher::decrypt(std::istream& in, std::ostream& out) {
    processStream(in, out, false);
}
