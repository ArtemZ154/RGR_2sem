#ifndef CIPHERMANAGER_H
#define CIPHERMANAGER_H

#include "ICipher.h"
#include <memory>

// Enum для выбора типа шифра, как в main.cpp
enum CipherType { MATRIX = 1, VIGENERE = 2, ENIGMA = 3, BACK = 4 };

class CipherManager {
public:
    // Фабричный метод для создания экземпляра шифра
    static std::unique_ptr<ICipher> createCipher(CipherType type);
};

#endif // CIPHERMANAGER_H
