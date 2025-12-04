#ifndef ENIGMACIPHER_H
#define ENIGMACIPHER_H

#include "ICipher.h"
#include <vector>
#include <string>
#include <map>

class EnigmaCipher : public ICipher {
public:
    EnigmaCipher();
    std::string encrypt(const std::string& text) override;
    std::string decrypt(const std::string& text) override;
    void encrypt(std::istream& in, std::ostream& out) override;
    void decrypt(std::istream& in, std::ostream& out) override;
    std::string generateKey() override;
    void setKey(const std::string& key) override;

private:
    // Внутренний класс для представления ротора
    class Rotor {
    public:
        Rotor(const std::string& mapping, char notch);
        void rotate();
        int forward(int pin);
        int backward(int pin);
        bool isAtNotch() const;
        void setPosition(int pos);
        int getPosition() const;
    private:
        std::string wiring;
        std::string reverse_wiring;
        char notchChar;
        int position; // 0-25
    };

    std::vector<Rotor> rotors;
    std::map<int, int> reflector;

    void setupRotors(const std::string& rotor_settings);
    char processChar(char c);
    void rotateRotors();
    
    // Вспомогательные функции
    std::string process(const std::string& text);
    void processStream(std::istream& in, std::ostream& out);
};

#endif // ENIGMACIPHER_H
