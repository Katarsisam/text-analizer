#ifndef STDIN_FILE_H
#define STDIN_FILE_H
#include <errno.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define BLOCK_SIZE 4096

/**
 * @brief Чтение из файла блоками по 4KB
 * @param filename Имя файла для чтения
 * @param sockfd Дескриптор сокета
 * @param buffer Буфер для хранения данных (должен быть не менее BLOCK_SIZE байт)
 * @param bytes_read Указатель для сохранения количества прочитанных байт
 * @return 0 в случае успеха, -1 в случае ошибки
 */

int read_file_blocks(const char* filename, int sockfd, BlockCrypto* block_crypto);
int read_stdin_blocks(int sockfd, BlockCrypto* block_crypto);

#endif // STDIN_FILE_H