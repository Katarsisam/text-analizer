#include "analyzer.h"

void init_analysis_result(AnalysisResult* result) {
    result->characters = 0;
    result->sentences = 0;
    result->words = 0;
}

void init_analysis_context_result(AnalysisContext* ctx) {
    ctx->in_sentence = false;
    ctx->in_word = false;
}

static bool is_utf8_start(unsigned char c) {
    return (c & 0x80) == 0 ||  // ASCII (0xxxxxxx)
           (c & 0xE0) == 0xC0; // Начало 2 байтного символа (110xxxxx)
}

static bool analyze(const unsigned char* block, size_t block_size,
                    AnalysisResult* result, bool* in_word, bool* in_sentence) {
    if(block == NULL || block_size == 0)
        return false;
    for(size_t i = 0; i < block_size; i++) {
        unsigned char curr = block[i];
        if(curr == '\0')
            continue;
        if(!is_utf8_start(curr)) {
            continue;
        }
        if(!isspace(curr)) {
            result->characters++;
        }

        if(curr == '.' || curr == '?' || curr == '!') {
            if(*in_sentence) {
                result->sentences++;
                *in_sentence = false;
            }
        } else if(!isspace(curr) && !ispunct(curr)) {
            *in_sentence = true;
        }

        if(isspace(curr) || ispunct(curr)) {
            if(*in_word) {
                result->words++;
                *in_word = false;
            }
        } else {
            if(!(*in_word)) {
                *in_word = true;
            }
        }
    }

    return true;
}

static void finalize_analysis(AnalysisResult* result, bool in_word,
                              bool in_sentence) {
    if(in_word) {
        result->words++;
    }
    if(in_sentence) {
        result->sentences++;
    }
}

void analyze_text_block(const unsigned char* block, size_t block_size,
                        AnalysisResult* result, bool is_last, AnalysisContext* context) {
    if(!is_last) {
        analyze(block, block_size, result, &(context->in_word), &(context->in_sentence));
    } else {
        finalize_analysis(result, context->in_word, context->in_sentence);
    }
}