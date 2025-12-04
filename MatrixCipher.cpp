#include "MatrixCipher.h"
#include <cmath>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <sstream>
#include <random>
#include <locale>
#include <codecvt>

// Подавляем предупреждения об устаревших функциях для чистоты вывода
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

MatrixCipher::MatrixCipher() : matrixSize(0), paddingChar(' ') {}

void MatrixCipher::setKey(const std::string& key) {
    try {
        if (!key.empty()) {
            matrixSize = std::stoi(key);
            if (matrixSize <= 0) {
                throw std::invalid_argument("Matrix size must be a positive integer.");
            }
        } else {
            matrixSize = 0;
        }
    } catch (const std::exception& e) {
        throw std::invalid_argument("Invalid key format for Matrix Cipher. Expected a positive integer or empty string.");
    }
}

std::string MatrixCipher::generateKey() {
    return "";
}

template<typename Func>
void spiral_traverse_from_center(int n, Func&& operation) {
    if (n <= 0) return;

    int x = (n - 1) / 2;
    int y = (n - 1) / 2;

    int dir = 0; // 0:U, 1:R, 2:D, 3:L
    int steps_to_turn = 1;
    int steps_count = 0;
    int turn_count = 0;

    for (int i = 0; i < n * n; ++i) {
        if (x >= 0 && x < n && y >= 0 && y < n) {
            operation(y, x, i);
        }

        switch (dir) {
            case 0: y--; break; // Up
            case 1: x++; break; // Right
            case 2: y++; break; // Down
            case 3: x--; break; // Left
        }
        steps_count++;

        if (steps_count == steps_to_turn) {
            steps_count = 0;
            dir = (dir + 1) % 4;
            turn_count++;
            if (turn_count == 2) {
                turn_count = 0;
                steps_to_turn++;
            }
        }
    }
}


std::string MatrixCipher::encrypt(const std::string& text) {
    if (text.empty()) {
        return "";
    }

    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    std::wstring w_text = converter.from_bytes(text);

    int n = matrixSize;
    if (n == 0) {
        n = static_cast<int>(ceil(sqrt(w_text.length())));
        if (n % 2 == 0) {
            n++;
        }
    }
    if (n % 2 == 0) {
        throw std::invalid_argument("Matrix size for this algorithm must be odd.");
    }
    
    size_t len = n * n;

    std::random_device rd;
    std::mt19937 gen(rd());
    // ИСПРАВЛЕНИЕ: Используем long для генератора, как того требует стандартная библиотека на macOS
    std::uniform_int_distribution<long> dis(L'\u0410', L'\u042F');
    while(w_text.length() < len){
        // Явно преобразуем сгенерированное число обратно в wchar_t
        w_text += static_cast<wchar_t>(dis(gen));
    }

    std::vector<std::vector<wchar_t>> matrix(n, std::vector<wchar_t>(n));
    for (size_t i = 0; i < len; ++i) {
        matrix[i / n][i % n] = w_text[i];
    }

    std::wstring encrypted_w_text(len, L'\0');
    spiral_traverse_from_center(n, [&](int r, int c, int index) {
        encrypted_w_text[index] = matrix[r][c];
    });

    return converter.to_bytes(encrypted_w_text);
}

std::string MatrixCipher::decrypt(const std::string& text) {
    if (text.empty()) {
        return "";
    }

    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    std::wstring w_text = converter.from_bytes(text);

    int n = static_cast<int>(sqrt(w_text.length()));
    if (n * n != w_text.length()) {
        throw std::runtime_error("Invalid encrypted text length for Matrix Cipher. Must be a perfect square.");
    }
    if (n % 2 == 0) {
        throw std::runtime_error("Invalid encrypted text for Matrix Cipher. Matrix size must be odd.");
    }
    
    matrixSize = n;
    size_t len = n * n;

    std::vector<std::vector<wchar_t>> matrix(n, std::vector<wchar_t>(n, 0));
    
    spiral_traverse_from_center(n, [&](int r, int c, int index) {
        matrix[r][c] = w_text[index];
    });

    std::wstring decrypted_w_text;
    decrypted_w_text.reserve(len);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            decrypted_w_text += matrix[i][j];
        }
    }
    
    return converter.to_bytes(decrypted_w_text);
}

std::string MatrixCipher::readStreamToString(std::istream& in) {
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

void MatrixCipher::encrypt(std::istream& in, std::ostream& out) {
    std::string content = readStreamToString(in);
    std::string encrypted_content = encrypt(content);
    out.write(encrypted_content.c_str(), encrypted_content.length());
}

void MatrixCipher::decrypt(std::istream& in, std::ostream& out) {
    std::string content = readStreamToString(in);
    std::string decrypted_content = decrypt(content);
    out.write(decrypted_content.c_str(), decrypted_content.length());
}

// Возвращаем настройки прагм по умолчанию
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
