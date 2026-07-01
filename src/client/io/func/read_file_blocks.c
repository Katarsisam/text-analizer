#include "block_crypto.h"
#include "network.h"
#include "stdin_file_io.h"

int read_file_blocks(const char* filename, int sockfd, BlockCrypto* block_crypto) {
    if(filename == NULL) {
        fprintf(stderr, "Ошибка: неверные параметры функции\n");
        return -1;
    }

    FILE* file = fopen(filename, "rb");
    if(file == NULL) {
        fprintf(stderr, "Ошибка открытия файла '%s': %s\n", filename,
                strerror(errno));
        return -1;
    }

    char* buffer = (char*)malloc(BLOCK_SIZE);
    if(buffer == NULL) {
        fprintf(stderr, "Ошибка выделения памяти: %s\n", strerror(errno));
        fclose(file);
        return -1;
    }

    size_t total_bytes = 0;
    size_t block_count = 0;
    printf("Начинаем чтение файла %s...\n", filename);
    while(1) {
        // Читаем блок данных
        size_t bytes_read = fread(buffer, 1, BLOCK_SIZE - 1, file);
        if(bytes_read > 0) {
            block_count++;
            total_bytes += bytes_read;
            buffer[bytes_read] = '\0';

            if(encrypt_and_send_data(sockfd, buffer, bytes_read + 1, block_crypto) < 0) {
                return -1;
            }

            // Обнуляем буфер для следующего чтения
            memset(buffer, 0, BLOCK_SIZE);
        }

        // Проверяем конец файла или ошибку
        if(feof(file)) {
            break;
        }

        if(ferror(file)) {
            fprintf(stderr, "Ошибка чтения из файла '%s': %s\n", filename,
                    strerror(errno));
            free(buffer);
            fclose(file);
            return -1;
        }
    }
    printf("Файл отправлен\n");
    printf("Итого: прочитано %zu блоков, %zu байт\n", block_count, total_bytes);

    free(buffer);
    // Контрольная проверка сокета на закрытие
    send_data(sockfd, NULL, 0);
    if(errno == EPIPE) {
        return -1;
    }
    if(fclose(file) != 0) {
        fprintf(stderr, "Ошибка закрытия файла '%s': %s\n", filename,
                strerror(errno));
        return -1;
    }
    if(total_bytes == 0) {
        return -1;
    }
    return 0;
}
