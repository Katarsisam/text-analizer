#include "../block_crypto.h"

unsigned char* decrypt_single_block(BlockCrypto* crypto, const EncryptedBlock* encrypted_block, size_t* output_length) {
    if (!crypto || !encrypted_block || !encrypted_block->data || !output_length) return NULL;

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return NULL;

    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, crypto->key, encrypted_block->iv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return NULL;
    }

    unsigned char* decrypted_data = malloc(encrypted_block->length + EVP_CIPHER_CTX_block_size(ctx));
    if (!decrypted_data) {
        EVP_CIPHER_CTX_free(ctx);
        return NULL;
    }

    int decrypted_length = 0;
    int final_length = 0;

    if (EVP_DecryptUpdate(ctx, decrypted_data, &decrypted_length, encrypted_block->data, encrypted_block->length) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(decrypted_data);
        return NULL;
    }

    if (EVP_DecryptFinal_ex(ctx, decrypted_data + decrypted_length, &final_length) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(decrypted_data);
        return NULL;
    }

    *output_length = decrypted_length + final_length;
    EVP_CIPHER_CTX_free(ctx);

    return decrypted_data;
}