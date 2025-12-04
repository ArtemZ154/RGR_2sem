#include "file_io.h"
#include <fstream>
#include <iterator> // Для std::istreambuf_iterator

byte_vector read_binary_file(const std::string& filename) {
    // Открываем файл в бинарном режиме (ios::binary) и в конце (ios::ate)
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }

    // Получаем размер файла
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg); // Возвращаемся в начало

    byte_vector buffer(size);
    if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        throw std::runtime_error("Не удалось прочитать файл: " + filename);
    }

    return buffer;
}

bool write_binary_file(const std::string& filename, const byte_vector& data) {
    std::ofstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        return false;
    }

    file.write(reinterpret_cast<const char*>(data.data()), data.size());
    return file.good();
}