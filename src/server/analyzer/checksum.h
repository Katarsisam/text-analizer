#ifndef CHECKSUM_H
#define CHECKSUM_H
#include "hashtable.h"
#include <openssl/evp.h>
/**
 * @struct ChecksumContext
 * @brief Структура для хранения состояния вычисления SHA-256 хэша.
 */
typedef struct ChecksumContext {
    EVP_MD_CTX* context;
} ChecksumContext;

/**
 * @brief Инициализирует новый контекст для инкрементального вычисления SHA-256 хэша.
 * @return Указатель на инициализированный ChecksumContext или NULL при ошибке.
 */
ChecksumContext* checksum_init();

/**
 * @brief Обновляет контекст хэширования новым куском данных.
 * @param context Контекст хэширования.
 * @param data Указатель на данные для хэширования.
 * @param len Длина данных в байтах.
 */
int checksum_update(ChecksumContext* context, const unsigned char* data, size_t len);

/**
 * @brief Завершает вычисление SHA-256 хэша и записывает результат.
 * @param context Контекст хэширования.
 * @param output_hash Буфер для записи итогового хэша (должен быть не менее SHA256_DIGEST_LENGTH байт).
 * @return 0 при успехе, -1 при ошибке (например, NULL указатели).
 */
int checksum_finalize(ChecksumContext* context, unsigned char* output_hash);

/**
 * @brief Проверяет наличие хэша в хранилище.
 * @param set Хэш-множество для поиска.
 * @param hash Хэш SHA-256 для проверки (32 байта).
 * @return 1, если хэш найден, 0, если не найден, -1 при ошибке.
 */
int checksum_check(HashSet* set, const unsigned char* hash);

/**
 * @brief Добавляет хэш в хэш-множество.
 * @param set Хэш-множество для добавления.
 * @param hash Хэш SHA-256 для добавления (32 байта).
 * @return 1, если хэш добавлен, 0, если хэш уже существует, -1 при ошибке.
 */
int checksum_store(HashSet* set, const unsigned char* hash);

/**
 * @brief Освобождает память, выделенную для контекста хэширования.
 * @param context Контекст хэширования для освобождения.
 */
void checksum_free(ChecksumContext* context);

#endif