#include "CipherManager.h"
#include "MatrixCipher.h"
#include "VigenereCipher.h"
#include "EnigmaCipher.h"
#include <stdexcept>

std::unique_ptr<ICipher> CipherManager::createCipher(CipherType type) {
    switch (type) {
        case MATRIX:
            return std::make_unique<MatrixCipher>();
        case VIGENERE:
            return std::make_unique<VigenereCipher>();
        case ENIGMA:
            return std::make_unique<EnigmaCipher>();
        default:
            // Возвращаем nullptr или бросаем исключение, если тип невалиден
            // В данном контексте меню, мы не должны сюда попадать
            return nullptr;
    }
}
