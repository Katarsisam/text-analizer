#include "../block_crypto.h"

BlockCrypto* create_crypto_system(size_t block_size, const unsigned char* key) {
    BlockCrypto* crypto = malloc(sizeof(BlockCrypto));
    if (!crypto) return NULL;
    
    crypto->block_size = block_size;
    
    if (key) {
        memcpy(crypto->key, key, AES_KEY_SIZE);
    } else {
        generate_random_key(crypto->key, AES_KEY_SIZE);
    }
    
    return crypto;
}

void free_crypto_system(BlockCrypto* crypto) {
    free(crypto);
}

void generate_random_key(unsigned char* key, size_t length) {
    if (!RAND_bytes(key, length)) {
        for (size_t i = 0; i < length; i++) {
            key[i] = rand() % 256;
        }
    }
}