#ifndef JSON_PARSER
#define JSON_PARSER
#include <ctype.h>
#include <malloc.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    JSON_NULL,
    JSON_BOOL,
    JSON_NUMBER,
    JSON_STRING,
    JSON_OBJECT
} json_type_t;

typedef struct json_object_t json_object_t;

/**
 * @struct json_value_t
 * @brief Универсальная структура для хранения значения любого типа JSON
 *
 * Использует union для экономии памяти - все типы данных занимают
 * одну область памяти размером с наибольший член union
 */
typedef struct json_value_t {
    json_type_t type;
    union {
        bool boolean;
        int number;
        char* string;
        json_object_t* object;
    } value;
} json_value_t;

/**
 * @struct json_object_t
 * @brief Структура, представляющая пару ключ-значение в JSON объекте
 *
 * Организована как односвязный список для хранения множества пар
 */
struct json_object_t {
    char* key;
    json_value_t value;
    json_object_t* next;
};

/**
 * @struct json_t
 * @brief Основная структура, представляющая весь JSON объект
 *
 * Содержит указатель на голову связного списка пар ключ-значение
 */
typedef struct {
    json_object_t* head;
} json_t;

/**
 * @brief Создает JSON значение типа bool
 * @param value Булево значение (true/false)
 * @return Заполненная структура json_value_t с типом JSON_BOOL
 */
json_value_t json_bool(bool value);

/**
 * @brief Создает JSON значение типа number (целое число)
 * @param value Целочисленное значение
 * @return Заполненная структура json_value_t с типом JSON_NUMBER
 */
json_value_t json_int(int value);

/**
 * @brief Создает JSON значение типа string
 * @param value Строковое значение (будет скопировано в динамическую память)
 * @return Заполненная структура json_value_t с типом JSON_STRING
 */
json_value_t json_string(const char* value);

/**
 * @brief Создает новый пустой JSON объект
 * @return Указатель на созданный JSON объект или NULL при ошибке выделения
 * памяти
 */

/**
 * @brief Создает новый пустой JSON объект
 * @return Указатель на созданный JSON объект или NULL при ошибке выделения
 * памяти
 */
json_t* json_create();

/**
 * @brief Добавляет булево значение в JSON объект
 * @param json Указатель на JSON объект
 * @param key Ключ (имя поля) для добавляемого значения
 * @param value Булево значение
 */
void json_add_bool(json_t* json_t, const char* key, bool value);

/**
 * @brief Добавляет целочисленное значение в JSON объект
 * @param json Указатель на JSON объект
 * @param key Ключ (имя поля) для добавляемого значения
 * @param value Целочисленное значение
 */
void json_add_int(json_t* json_t, const char* key, int value);

/**
 * @brief Добавляет строковое значение в JSON объект
 * @param json Указатель на JSON объект
 * @param key Ключ (имя поля) для добавляемого значения
 * @param value Строковое значение (будет скопировано)
 */
void json_add_string(json_t* json_t, const char* key, const char* value);

/**
 * @brief Преобразует JSON объект в строку в формате JSON
 * @param json_obj Указатель на JSON объект для сериализации
 * @return Строка в формате JSON (нужно освободить free) или NULL при ошибке
 */
char* json_to_string(const json_t* json_obj);

/**
 * @brief Выводит JSON объект в виде форматированной строки в stdout
 * @param json Указатель на JSON объект для вывода
 */
void json_print(const json_t* json);

/**
 * @brief Парсит строку в формате JSON и создает JSON объект
 * @param str Строка в формате JSON для парсинга
 * @return Указатель на созданный JSON объект или NULL при ошибке парсинга
 */
json_t* json_parse(const char* str);

/**
 * @brief Освобождает всю память, занятую JSON объектом
 * @param json Указатель на JSON объект для освобождения
 */
void json_free(json_t* json);

/**
 * @brief Извлекает булево значение по ключу из JSON объекта
 * @param json_obj Указатель на JSON объект
 * @param key Ключ для поиска значения
 * @param result Указатель для сохранения результата
 * @return true если ключ найден и значение имеет правильный тип, иначе false
 */
bool json_get_bool(const json_t* json_obj, const char* key, bool* result);

/**
 * @brief Извлекает целочисленное значение по ключу из JSON объекта
 * @param json_obj Указатель на JSON объект
 * @param key Ключ для поиска значения
 * @param result Указатель для сохранения результата
 * @return true если ключ найден и значение имеет правильный тип, иначе false
 */
bool json_get_int(const json_t* json_obj, const char* key, int* result);

/**
 * @brief Извлекает строковое значение по ключу из JSON объекта
 * @param json_obj Указатель на JSON объект
 * @param key Ключ для поиска значения
 * @param result Указатель для сохранения результата (строка будет выделена в
 * куче)
 * @return true если ключ найден и значение имеет правильный тип, иначе false
 * @note Вызывающая сторона должна освободить память результата с помощью free()
 */
bool json_get_string(const json_t* json_obj, const char* key, char** result);
#endif