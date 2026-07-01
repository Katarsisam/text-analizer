#include "../block_crypto.h"

EncryptedBlock* encrypt_single_block(BlockCrypto* crypto, const unsigned char* plaintext, size_t length) {
    if (!crypto || !plaintext || length == 0) return NULL;

    EncryptedBlock* encrypted_block = malloc(sizeof(EncryptedBlock));
    if (!encrypted_block) return NULL;

    if (!RAND_bytes(encrypted_block->iv, AES_IV_SIZE)) {
        free(encrypted_block);
        return NULL;
    }

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        free(encrypted_block);
        return NULL;
    }

    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, crypto->key, encrypted_block->iv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(encrypted_block);
        return NULL;
    }

    encrypted_block->data = malloc(length + EVP_CIPHER_CTX_block_size(ctx));
    if (!encrypted_block->data) {
        EVP_CIPHER_CTX_free(ctx);
        free(encrypted_block);
        return NULL;
    }

    int encrypted_length = 0;
    int final_length = 0;

    if (EVP_EncryptUpdate(ctx, encrypted_block->data, &encrypted_length, plaintext, length) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(encrypted_block->data);
        free(encrypted_block);
        return NULL;
    }

    if (EVP_EncryptFinal_ex(ctx, encrypted_block->data + encrypted_length, &final_length) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(encrypted_block->data);
        free(encrypted_block);
        return NULL;
    }

    encrypted_block->length = encrypted_length + final_length;
    EVP_CIPHER_CTX_free(ctx);

    return encrypted_block;
}