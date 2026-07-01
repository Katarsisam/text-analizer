#include "checksum.h"

ChecksumContext* checksum_init() {
    ChecksumContext* ctx = (ChecksumContext*)malloc(sizeof(ChecksumContext));
    if(!ctx) {
        return NULL;
    }
    ctx->context = EVP_MD_CTX_new();
    if(!ctx->context) {
        free(ctx);
        return NULL;
    }
    if(EVP_DigestInit_ex(ctx->context, EVP_sha256(), NULL) != 1) {
        EVP_MD_CTX_free(ctx->context);
        free(ctx);
        return NULL;
    }
    return ctx;
}

int checksum_update(ChecksumContext* context, const unsigned char* data, size_t len) {
    if(!context) {
        return -1;
    }
    if(EVP_DigestUpdate(context->context, data, len) != 1) {
        return -1;
    }
    return 1;
}

int checksum_finalize(ChecksumContext* context, unsigned char* output_hash) {
    if(!context) {
        return -1;
    }
    unsigned int len;
    if(EVP_DigestFinal_ex(context->context, output_hash, &len) != 1) {
        return -1;
    }
    return 1;
}

int checksum_check(HashSet* set, const unsigned char* hash) {
    if(!set || !hash) {
        return -1;
    }
    if(hashset_find(set, hash)) {
        return 1;
    }
    return 0;
}

int checksum_store(HashSet* set, const unsigned char* hash) {
    if(!set || !hash) {
        return -1;
    }
    if(hashset_add(set, hash)) {
        return 1;
    }
    return 0;
}

void checksum_free(ChecksumContext* context) {
    if(context) {
        EVP_MD_CTX_free(context->context);
        free(context);
    }
}