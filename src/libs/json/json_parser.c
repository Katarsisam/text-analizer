#include "json_parser.h"
#define BASE_SIZE 3;          // "{}" + \0
#define KEY_FORMAT_SIZE 5;    // "\"\":"
#define COMMA_SPACE_SIZE 2;   // ", "
#define STRING_QUOTES_SIZE 2; // ""
#define MAX_INT_SYMBOLS 10    // Максимальное количество символов для int

json_t* json_create() {
    json_t* json_obj = (json_t*)malloc(sizeof(json_t));
    if(json_obj) {
        json_obj->head = NULL;
    }
    return json_obj;
}

json_value_t json_bool(bool value) {
    json_value_t val;
    val.type = JSON_BOOL;
    val.value.boolean = value;
    return val;
}

json_value_t json_int(int value) {
    json_value_t val;
    val.type = JSON_NUMBER;
    val.value.number = value;
    return val;
}

json_value_t json_string(const char* value) {
    json_value_t val;
    val.type = JSON_STRING;
    val.value.string = strdup(value);
    return val;
}

static void json_add_field(json_t* json, const char* key, json_value_t value) {
    json_object_t* new_obj = (json_object_t*)malloc(sizeof(json_object_t));
    if(!new_obj)
        return;
    new_obj->value = value;
    new_obj->next = json->head;
    new_obj->key = strdup(key);
    json->head = new_obj;
}

void json_add_bool(json_t* json, const char* key, bool value) {
    json_add_field(json, key, json_bool(value));
}

void json_add_int(json_t* json, const char* key, int value) {
    json_add_field(json, key, json_int(value));
}
void json_add_string(json_t* json, const char* key, const char* value) {
    json_add_field(json, key, json_string(value));
}

static void json_value_to_string(const json_value_t* value, char** buffer,
                                 size_t* size, size_t* pos) {
    switch(value->type) {
    case JSON_BOOL:
        *pos += snprintf(*buffer + *pos, *size - *pos,
                         value->value.boolean ? "true" : "false");
        break;
    case JSON_NUMBER:
        *pos +=
            snprintf(*buffer + *pos, *size - *pos, "%d", value->value.number);
        break;
    case JSON_STRING:
        *pos += snprintf(*buffer + *pos, *size - *pos, "\"%s\"",
                         value->value.string);
        break;
    default:
        break;
    }
}

char* json_to_string(const json_t* json) {
    if(!json || !json->head)
        return strdup("{}");

    size_t size = BASE_SIZE;
    json_object_t* current = json->head;

    // Подсчет размера буфера
    while(current) {
        size += strlen(current->key) + KEY_FORMAT_SIZE;
        switch(current->value.type) {
        case JSON_BOOL:
            size +=
                current->value.value.boolean ? strlen("true") : strlen("false");
            break;
        case JSON_NUMBER:
            size += MAX_INT_SYMBOLS;
            break;
        case JSON_STRING:
            size += strlen(current->value.value.string) + STRING_QUOTES_SIZE;
            break;
        default:
            break;
        }
        if(current->next)
            size += COMMA_SPACE_SIZE;
        current = current->next;
    }

    char* res_buff = (char*)malloc(size);
    if(!res_buff) {
        return NULL;
    }

    size_t pos = 0;
    pos += snprintf(res_buff + pos, size - pos, "{");
    current = json->head;
    while(current) {
        pos += snprintf(res_buff + pos, size - pos, "\"%s\":", current->key);
        json_value_to_string(&(current->value), &res_buff, &size, &pos);
        if(current->next) {
            pos += snprintf(res_buff + pos, size - pos, ", ");
        }
        current = current->next;
    }
    pos += snprintf(res_buff + pos, size - pos, "}");
    res_buff[pos] = '\0';
    return res_buff;
}

void json_print(const json_t* json) {
    char* str = json_to_string(json);
    if(str) {
        printf("%s\n", str);
        free(str);
    }
}

static void skip_space(const char** str) {
    while(**str && isspace(**str))
        (*str)++;
}

static char* parse_string(const char** str) {
    if(**str != '"')
        return NULL;
    (*str)++;

    const char* first = *str;
    while(**str && **str != '"')
        (*str)++;
    if(**str != '"')
        return NULL;
    size_t size = *str - first;
    char* res = (char*)malloc(size + 1);
    if(!res)
        return NULL;

    strncpy(res, first, size);
    res[size] = '\0';
    (*str)++;
    return res;
}

static json_value_t parse_value(const char** str) {
    json_value_t value;
    skip_space(str);

    if(strncmp(*str, "true", 4) == 0) {
        value = json_bool(true);
        *str += 4;
    } else if(strncmp(*str, "false", 5) == 0) {
        value = json_bool(false);
        *str += 5;
    } else if(strncmp(*str, "null", 4) == 0) {
        value.type = JSON_NULL;
        *str += 5;
    } else if(**str == '"') {
        char* str_value = parse_string(str);
        value = json_string(str_value);
        free(str_value);
    } else if(isdigit(**str) || **str == '-') {
        char* end;
        int int_value = strtol(*str, &end, MAX_INT_SYMBOLS);
        value = json_int(int_value);
        *str = end;
    } else {
        value.type = JSON_NULL;
    }
    return value;
}

json_t* json_parse(const char* str) {
    json_t* json = json_create();
    skip_space(&str);
    if(*str != '{') {
        free(json);
        return NULL;
    }

    str++;

    while(*str || *str != '}') {
        skip_space(&str);
        char* key = parse_string(&str);
        if(!key)
            break;

        skip_space(&str);

        if(*str != ':') {
            free(key);
            break;
        }

        str++;
        skip_space(&str);
        json_value_t value = parse_value(&str);
        json_add_field(json, key, value);
        free(key);
        skip_space(&str);
        if(*str == ',')
            str++;
    }
    return json;
}

void json_free_value(json_value_t value) {
    if(value.type == JSON_STRING && value.value.string) {
        free(value.value.string);
    }
}

void json_free(json_t* json) {
    if(!json)
        return;

    json_object_t* current = json->head;
    while(current) {
        json_object_t* next = current->next;
        free(current->key);
        json_free_value(current->value);
        free(current);
        current = next;
    }
    free(json);
}

// Функции получения значений
bool json_get_bool(const json_t* json, const char* key, bool* result) {
    json_object_t* current = json->head;
    while(current) {
        if(strcmp(current->key, key) == 0 &&
           current->value.type == JSON_BOOL) {
            *result = current->value.value.boolean;
            return true;
        }
        current = current->next;
    }
    return false;
}

bool json_get_int(const json_t* json, const char* key, int* result) {
    json_object_t* current = json->head;
    while(current) {
        if(strcmp(current->key, key) == 0 &&
           current->value.type == JSON_NUMBER) {
            *result = current->value.value.number;
            return true;
        }
        current = current->next;
    }
    return false;
}

bool json_get_string(const json_t* json, const char* key, char** result) {
    json_object_t* current = json->head;
    while(current) {
        if(strcmp(current->key, key) == 0 &&
           current->value.type == JSON_STRING) {
            *result = current->value.value.string;
            return true;
        }
        current = current->next;
    }
    return false;
}