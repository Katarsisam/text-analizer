#include "../block_crypto.h"
#include <locale.h>
#include <wchar.h>

void print_hex(const char* label, const unsigned char* data, size_t length) {
    printf("%s: ", label);
    const size_t display_length = (length > HEX_PREVIEW_BYTES) ? HEX_PREVIEW_BYTES : length;
    
    for (size_t i = 0; i < display_length; i++) {
        printf("%02x", data[i]);
    }
    if (length > HEX_PREVIEW_BYTES) printf("...");
    printf("\n");
}

void print_utf8_string(const char* label, const unsigned char* data, size_t length) {
    printf("%s: ", label);
    
    // Выводим текст как есть (предполагая UTF-8)
    const size_t display_length = (length > MAX_PREVIEW_LENGTH) ? MAX_PREVIEW_LENGTH : length;
    
    for (size_t i = 0; i < display_length; i++) {
        // Останавливаемся на нулевом байте
        if (data[i] == 0) {
            break;
        }
        printf("%c", data[i]);
    }
    
    if (length > MAX_PREVIEW_LENGTH) printf("...");
    printf("\n");
    
    // Дополнительно выводим hex для отладки
    printf("Hex preview: ");
    const size_t hex_display_length = (length > HEX_PREVIEW_BYTES) ? HEX_PREVIEW_BYTES : length;
    
    for (size_t i = 0; i < hex_display_length; i++) {
        printf("%02x ", data[i]);
    }
    if (length > HEX_PREVIEW_BYTES) printf("...");
    printf("\n");
}

void cleanup_encrypted_block(EncryptedBlock* block) {
    if (block) {
        if (block->data) {
            free(block->data);
        }
        free(block);
    }
}