#include "common.h"
#include "stdin_file_io.h"

int read_stdin_blocks(int sockfd, BlockCrypto* block_crypto) {
    char* buffer = (char*)malloc(BLOCK_SIZE);
    if(buffer == NULL) {
        fprintf(stderr, "Ошибка выделения памяти: %s\n", strerror(errno));
        return -1;
    }

    size_t total_bytes = 0;
    size_t block_count = 0;

    printf("Ввод данных (Ctrl+D для завершения):\n");

    while(1) {
        // Читаем блок данных из stdin
        size_t bytes_read = fread(buffer, 1, BLOCK_SIZE - 1, stdin);

        if(bytes_read > 0) {
            block_count++;
            total_bytes += bytes_read;
            buffer[bytes_read] = '\0';

            // Выводим блок в сокет
            printf("=== БЛОК %zu (%zu байт) ===\n", block_count, bytes_read);
            if(encrypt_and_send_data(sockfd, buffer, bytes_read + 1, block_crypto) < 0) {
                return -1;
            }

            // Обнуляем буфер для следующего чтения
            memset(buffer, 0, BLOCK_SIZE);
        }

        // Проверяем конец ввода или ошибку
        if(feof(stdin)) {
            break;
        }

        if(ferror(stdin)) {
            fprintf(stderr, "Ошибка чтения из stdin: %s\n", strerror(errno));
            clearerr(stdin);
            free(buffer);
            return -1;
        }
    }

    printf("Итого: прочитано %zu блоков, %zu байт из stdin\n", block_count,
           total_bytes);
    free(buffer);
    // Контрольная проверка сокета на закрытие
    send_data(sockfd, NULL, 0);
    if(errno == EPIPE) {
        return -1;
    }
    if(total_bytes == 0) {
        return -1;
    }
    return 0;
}