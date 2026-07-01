#ifndef HASH_TABLE
#define HASH_TABLE
#include <openssl/sha.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 1024
#define CAPACITY_LIMIT 0.7
/**
 * @struct HashNode
 * @brief Представляет отдельный узел в хэш-множестве, содержащий ключ (SHA-256 хеш) и статус занятости.
 */
typedef struct HashNode {
    unsigned char key[SHA256_DIGEST_LENGTH];
    bool is_occupied;
} HashNode;

/**
 * @struct HashSet
 * @brief Структура данных хэш-множества для хранения уникальных ключей SHA-256.
 */
typedef struct HashSet {
    HashNode* slots;
    size_t capacity;
    size_t count;
} HashSet;

/**
 * @brief Инициализирует новое хэш-множество с начальной емкостью.
 * @return Указатель на инициализированное хэш-множество или NULL при ошибке.
 */
HashSet* hashset_init();

/**
 * @brief Добавляет ключ в хэш-множество.
 * @param set Хэш-множество, в которое добавляется ключ.
 * @param key Ключ SHA-256 для добавления (32 байта).
 * @return 1, если ключ добавлен, 0, если ключ уже существует, -1 при ошибке.
 */
int hashset_add(HashSet* set, const unsigned char* key);

/**
 * @brief Проверяет наличие ключа в хэш-множестве.
 * @param set Хэш-множество для поиска.
 * @param key Ключ SHA-256 для поиска (32 байта).
 * @return 1, если ключ найден, 0, если не найден.
 */
int hashset_find(HashSet* set, const unsigned char* key);

/**
 * @brief Освобождает память, выделенную для хэш-множества.
 * @param set Хэш-множество для освобождения.
 */
void hashset_free(HashSet* set);

#endif