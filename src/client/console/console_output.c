#include "console_output.h"

static void print_json(const json_t* json) {
    if(!json || !json->head) {
        printf("Empty JSON object\n");
        return;
    }
    printf("\n");
    bool is_duplicated = false;
    int words_total = 0;
    int sentences_total = 0;
    char* characters_total_str = NULL;
    bool response_correct =
        json_get_bool(json, "is_duplicated", &is_duplicated) &&
        json_get_int(json, "words_total", &words_total) &&
        json_get_int(json, "sentences_total", &sentences_total) &&
        json_get_string(json, "characters_total", &characters_total_str);

    if(!response_correct) {
        printf("Invalid response format.\n");
        return;
    }
    printf(" Is duplicated : \033[32m%s\033[0m \n", is_duplicated ? "true" : "false");
    printf(" Number of words : \033[32m%d\033[0m \n", words_total);
    printf(" Number of sentences : \033[32m%d\033[0m \n", sentences_total);
    printf(" Number of characters : \033[32m%s\033[0m \n", characters_total_str);
    printf("\n\n");
}

void json_to_console(char* json_as_str) {
    json_t* json = json_parse(json_as_str);
    printf("\n\033[31m=============== ANALYSIS RESULTS ================\033[0m\n");
    print_json(json);
    json_free(json);
}
