#ifndef VIGENERECIPHER_H
#define VIGENERECIPHER_H

#include "ICipher.h"

class VigenereCipher : public ICipher {
public:
    VigenereCipher();
    std::string encrypt(const std::string& text) override;
    std::string decrypt(const std::string& text) override;
    void encrypt(std::istream& in, std::ostream& out) override;
    void decrypt(std::istream& in, std::ostream& out) override;
    std::string generateKey() override;
    void setKey(const std::string& key) override;

private:
    std::string currentKey;
    
    // Вспомогательная функция для обработки символов
    char transform(char textChar, char keyChar, bool encrypt);
    std::string process(const std::string& text, bool encrypt);
    void processStream(std::istream& in, std::ostream& out, bool encrypt);
};

#endif // VIGENERECIPHER_H
