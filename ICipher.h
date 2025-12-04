#ifndef ICIPHER_H
#define ICIPHER_H

#include <string>
#include <iostream>

// Абстрактный базовый класс (интерфейс) для всех шифров
class ICipher {
public:
    virtual ~ICipher() = default;

    // Шифрование строки
    virtual std::string encrypt(const std::string& text) = 0;
    // Дешифрование строки
    virtual std::string decrypt(const std::string& text) = 0;

    // Шифрование потока (для файлов)
    virtual void encrypt(std::istream& in, std::ostream& out) = 0;
    // Дешифрование потока (для файлов)
    virtual void decrypt(std::istream& in, std::ostream& out) = 0;

    // Генерация случайного ключа, специфичного для алгоритма
    virtual std::string generateKey() = 0;
    // Установка ключа для шифрования/дешифрования
    virtual void setKey(const std::string& key) = 0;
};

#endif // ICIPHER_H
