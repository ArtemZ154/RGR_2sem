#include <iostream>
#include <string>
#include <memory>
#include <limits>
#include <fstream>
#include <stdexcept>
#include <clocale> // Для setlocale

#include "ICipher.h"
#include "CipherManager.h"
#include "MatrixCipher.h"
#include "VigenereCipher.h"
#include "EnigmaCipher.h"

// --- Enums for Menu Navigation ---
enum MainOption { WORK_WITH_CIPHERS = 1, EXIT = 2 };
// CipherType enum уже определен в CipherManager.h
enum Operation { ENCRYPT_TEXT = 1, DECRYPT_TEXT = 2, ENCRYPT_FILE = 3, DECRYPT_FILE = 4, GENERATE_KEY = 5, BACK_TO_CIPHERS = 6 };

// --- Function Prototypes for UI ---
void clearScreen();
void printMainMenu();
void printCipherMenu();
void printOperationMenu(const std::string& cipherName);
int getMenuChoice(int min, int max);
bool checkPassword();

// --- Function Prototypes for Handlers ---
void handleCipherOperations(std::unique_ptr<ICipher>& cipher);
void handleTextEncryption(ICipher* cipher);
void handleTextDecryption(ICipher* cipher);
void handleFileEncryption(ICipher* cipher);
void handleFileDecryption(ICipher* cipher);
void handleKeyGeneration(ICipher* cipher);
void handleSetKey(ICipher* cipher);

// --- Main Application Logic ---
int main() {
    setlocale(LC_ALL, "Russian"); // Для корректного отображения кириллицы

    if (!checkPassword()) {
        std::cout << "Неверный пароль. Выход." << std::endl;
        return 1;
    }

    while (true) {
        clearScreen();
        printMainMenu();
        MainOption mainChoice = static_cast<MainOption>(getMenuChoice(1, 2));

        if (mainChoice == EXIT) {
            break;
        }

        bool backToMain = false;
        while (!backToMain) {
            clearScreen();
            printCipherMenu();
            CipherType cipherChoice = static_cast<CipherType>(getMenuChoice(1, 4));

            if (cipherChoice == BACK) {
                backToMain = true;
                continue;
            }

            try {
                std::unique_ptr<ICipher> cipher = CipherManager::createCipher(cipherChoice);
                handleCipherOperations(cipher);
            } catch (const std::exception& e) {
                std::cerr << "Ошибка: " << e.what() << std::endl;
                std::cout << "Нажмите Enter для продолжения...";
                std::cin.get();
            }
        }
    }

    std::cout << "Выход из программы." << std::endl;
    return 0;
}

// --- UI Implementation ---

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printMainMenu() {
    std::cout << "===== РГР 'Алгоритмы Шифрования' =====\n";
    std::cout << "1. Работа с шифрами\n";
    std::cout << "2. Выход\n";
    std::cout << "======================================\n";
    std::cout << "Введите ваш выбор: ";
}

void printCipherMenu() {
    std::cout << "===== Выберите шифр =====\n";
    std::cout << "1. Матричный шифр\n";
    std::cout << "2. Шифр Виженера\n";
    std::cout << "3. Шифр Энигма\n";
    std::cout << "4. Назад в главное меню\n";
    std::cout << "=========================\n";
    std::cout << "Введите ваш выбор: ";
}

void printOperationMenu(const std::string& cipherName) {
    std::cout << "===== Операции: " << cipherName << " =====\n";
    std::cout << "1. Зашифровать текст\n";
    std::cout << "2. Расшифровать текст\n";
    std::cout << "3. Зашифровать файл\n";
    std::cout << "4. Расшифровать файл\n";
    std::cout << "5. Сгенерировать и установить новый ключ\n";
    std::cout << "6. Назад к выбору шифра\n";
    std::cout << "==========================================\n";
    std::cout << "Введите ваш выбор: ";
}

int getMenuChoice(int min, int max) {
    int choice;
    while (true) {
        std::cin >> choice;
        if (std::cin.good() && choice >= min && choice <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear buffer
            return choice;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Неверный ввод. Пожалуйста, введите число от " << min << " до " << max << ": ";
    }
}

bool checkPassword() {
    std::string password;
    std::cout << "Введите пароль: ";
    std::cin >> password;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear buffer
    return password == "1905";
}

// --- Handlers Implementation ---

void handleCipherOperations(std::unique_ptr<ICipher>& cipher) {
    std::string cipherName;
    if (dynamic_cast<MatrixCipher*>(cipher.get())) cipherName = "Матричный шифр";
    else if (dynamic_cast<VigenereCipher*>(cipher.get())) cipherName = "Шифр Виженера";
    else if (dynamic_cast<EnigmaCipher*>(cipher.get())) cipherName = "Шифр Энигма";

    handleSetKey(cipher.get());

    while (true) {
        clearScreen();
        printOperationMenu(cipherName);
        Operation opChoice = static_cast<Operation>(getMenuChoice(1, 6));

        if (opChoice == BACK_TO_CIPHERS) {
            return;
        }

        try {
            switch (opChoice) {
                case ENCRYPT_TEXT:      handleTextEncryption(cipher.get()); break;
                case DECRYPT_TEXT:      handleTextDecryption(cipher.get()); break;
                case ENCRYPT_FILE:      handleFileEncryption(cipher.get()); break;
                case DECRYPT_FILE:      handleFileDecryption(cipher.get()); break;
                case GENERATE_KEY:      handleKeyGeneration(cipher.get()); break;
                default: break;
            }
        } catch (const std::exception& e) {
            std::cerr << "\nПроизошла ошибка: " << e.what() << std::endl;
        }

        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.get();
    }
}

void handleSetKey(ICipher* cipher) {
    std::string key;
    std::cout << "Введите ключ (или оставьте пустым для авто-генерации/умолчания): ";
    std::getline(std::cin, key);
    try {
        if (key.empty()) {
             if (dynamic_cast<VigenereCipher*>(cipher) || dynamic_cast<EnigmaCipher*>(cipher)) {
                key = cipher->generateKey();
                std::cout << "Сгенерированный ключ: " << key << std::endl;
            }
        }
        cipher->setKey(key);
        std::cout << "Ключ установлен." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при установке ключа: " << e.what() << std::endl;
        handleSetKey(cipher);
    }
}

void handleTextEncryption(ICipher* cipher) {
    std::string text;
    std::cout << "Введите текст для шифрования: ";
    std::getline(std::cin, text);
    std::string encrypted = cipher->encrypt(text);
    std::cout << "Зашифрованный текст: " << encrypted << std::endl;
}

void handleTextDecryption(ICipher* cipher) {
    std::string text;
    std::cout << "Введите текст для расшифровки: ";
    std::getline(std::cin, text);
    std::string decrypted = cipher->decrypt(text);
    std::cout << "Расшифрованный текст: " << decrypted << std::endl;
}

void handleFileEncryption(ICipher* cipher) {
    std::string in_filename, out_filename;
    std::cout << "Введите путь к входному файлу: ";
    std::getline(std::cin, in_filename);
    std::cout << "Введите путь к выходному файлу: ";
    std::getline(std::cin, out_filename);

    std::ifstream inFile(in_filename, std::ios::binary);
    if (!inFile) {
        throw std::runtime_error("Входной файл не найден.");
    }

    std::ofstream outFile(out_filename, std::ios::binary);
    if (!outFile) {
        throw std::runtime_error("Не удалось создать или открыть выходной файл.");
    }

    std::cout << "Шифрование файла..." << std::endl;
    cipher->encrypt(inFile, outFile);
    std::cout << "Файл успешно зашифрован." << std::endl;
}

void handleFileDecryption(ICipher* cipher) {
    std::string in_filename, out_filename;
    std::cout << "Введите путь к входному файлу: ";
    std::getline(std::cin, in_filename);
    std::cout << "Введите путь к выходному файлу: ";
    std::getline(std::cin, out_filename);

    std::ifstream inFile(in_filename, std::ios::binary);
    if (!inFile) {
        throw std::runtime_error("Входной файл не найден.");
    }

    std::ofstream outFile(out_filename, std::ios::binary);
    if (!outFile) {
        throw std::runtime_error("Не удалось создать или открыть выходной файл.");
    }

    std::cout << "Расшифровка файла..." << std::endl;
    cipher->decrypt(inFile, outFile);
    std::cout << "Файл успешно расшифрован." << std::endl;
}

void handleKeyGeneration(ICipher* cipher) {
    std::string newKey = cipher->generateKey();
    std::cout << "Сгенерирован новый ключ: " << newKey << std::endl;
    try {
        cipher->setKey(newKey);
        std::cout << "Новый ключ установлен." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при установке нового ключа: " << e.what() << std::endl;
    }
}
