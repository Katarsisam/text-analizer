#ifndef BLOCK_CRYPTO_H
#define BLOCK_CRYPTO_H

#include <openssl/evp.h>
#include <openssl/rand.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AES_KEY_SIZE 32
#define AES_IV_SIZE 16

// Константы для отображения текста
#define MAX_PREVIEW_LENGTH 100
#define HEX_PREVIEW_BYTES 24
#define DEBUG_HEX_BYTES 16

typedef struct {
    unsigned char* data;
    size_t length;
    unsigned char iv[AES_IV_SIZE];
} EncryptedBlock;

typedef struct {
    size_t block_size;
    unsigned char key[AES_KEY_SIZE];
} BlockCrypto;

// Функции для одного блока
EncryptedBlock* encrypt_single_block(BlockCrypto* crypto, const unsigned char* plaintext, size_t length);
unsigned char* decrypt_single_block(BlockCrypto* crypto, const EncryptedBlock* encrypted_block, size_t* output_length);

// Вспомогательные функции
BlockCrypto* create_crypto_system(size_t block_size, const unsigned char* key);
void free_crypto_system(BlockCrypto* crypto);
void generate_random_key(unsigned char* key, size_t length);
void print_hex(const char* label, const unsigned char* data, size_t length);
void cleanup_encrypted_block(EncryptedBlock* block);
void print_utf8_string(const char* label, const unsigned char* data, size_t length);

#endif