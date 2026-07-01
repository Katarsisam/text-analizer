#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Структура для хранения результатов анализа текста
// Содержит счетчики для различных метрик текста
typedef struct AnalysisResult {
    size_t sentences;
    size_t words;
    size_t characters;
    bool is_duplicated;
} AnalysisResult;

// Структура для хранения контекста анализа текста
// Содержит флаги состояний анализа
typedef struct AnalysisContext {
    bool in_word;
    bool in_sentence;
} AnalysisContext;

/**      Инициализирует структуру AnalysisResult нулевыми значениями
 *@param result - указатель на структуру для инициализации
 */
void init_analysis_result(AnalysisResult* result);

/**      Инициализирует структуру AnalysisResult нулевыми значениями
 *@param ctx - указатель на структуру контекста анализа для инициализации
 */
void init_analysis_context_result(AnalysisContext* ctx);

/**  @brief Основная публичная функция для анализа текстового блока
 * @param block - указатель на блок текста для анализа (чанк данных)
 * @param block_size - размер блока в байтах
 * @param result - указатель на структуру AnalysisResult для накопления
 * результатов
 * @param is_last - флаг, указывающий что это последний блок в тексте
 *           если true, выполняется финализация анализа
 *           если false, состояние сохраняется для следующих блоков
 * @param context - указатель на структуру AnalysisContext для хранения контекста анализа
 */
void analyze_text_block(const unsigned char* block, size_t block_size,
                        AnalysisResult* result, bool is_last, AnalysisContext* context);
