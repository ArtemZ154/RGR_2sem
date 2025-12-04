#ifndef MATRIXCIPHER_H
#define MATRIXCIPHER_H

#include "ICipher.h"
#include <vector>

class MatrixCipher : public ICipher {
public:
    MatrixCipher();
    std::string encrypt(const std::string& text) override;
    std::string decrypt(const std::string& text) override;
    void encrypt(std::istream& in, std::ostream& out) override;
    void decrypt(std::istream& in, std::ostream& out) override;
    std::string generateKey() override;
    void setKey(const std::string& key) override;

private:
    int matrixSize;
    char paddingChar;

    std::string readStreamToString(std::istream& in);
};

#endif // MATRIXCIPHER_H
