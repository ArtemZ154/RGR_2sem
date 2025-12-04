#ifndef FILE_IO_H
#define FILE_IO_H

#include <string>
#include <vector>

// Тип данных для хранения бинарных данных
using byte_vector = std::vector<unsigned char>;

/*
 * Читает весь файл в бинарном режиме.
 * @param filename - Имя файла.
 * @return - Вектор байт. Выбрасывает исключение при ошибке.
 */
byte_vector read_binary_file(const std::string& filename);

/*
 * Записывает вектор байт в файл в бинарном режиме.
 * @param filename - Имя файла.
 * @param data - Вектор байт для записи.
 * @return - true в случае успеха, false в случае ошибки.
 */
bool write_binary_file(const std::string& filename, const byte_vector& data);

#endif // FILE_IO_H