#include "logger.h"

static FILE* loger_fd = 0;
pthread_mutex_t write_log_mutex; // мьютекс для разграничения доступа

int logger_init(char* log_file_name) {
    loger_fd = fopen(log_file_name, "w");
    if(loger_fd == NULL) {
        return -1;
    }
    pthread_mutex_init(&write_log_mutex, NULL);
    log_message(INFO, "Logger is running");
    return 1;
}

int log_message(enum log_level lg_lv, char* str, ...) {
    if(loger_fd == 0) {
        return -1;
    }
    pthread_mutex_lock(&write_log_mutex);
    switch(lg_lv) {
    case INFO:
        fprintf(loger_fd, "[INFO] ");
        break;
    case WARNING:
        fprintf(loger_fd, "[WARNING] ");
        break;
    case ERROR:
        fprintf(loger_fd, "[ERROR] ");
        break;
    default:
        fprintf(loger_fd, "[UNKOWN] ");
        break;
    }

    time_t current_time;
    time(&current_time);
    char* ctime_no_newline = strtok(ctime(&current_time), "\n");
    fprintf(loger_fd, "%s : ", ctime_no_newline);

    va_list ptr;
    va_start(ptr, str);

    // char array to store token
    char token[1000];
    // index of where to store the characters of str in
    // token
    int k = 0;

    // parsing the formatted string
    for(int i = 0; str[i] != '\0'; i++) {
        token[k++] = str[i];

        if(str[i + 1] == '%' || str[i + 1] == '\0') {
            token[k] = '\0';
            k = 0;
            if(token[0] != '%') {
                fprintf(loger_fd, "%s", token); // printing the whole token if
                                                // it is not a format specifier
            } else {
                int j = 1;
                char ch1 = 0;

                // this loop is required when printing
                // formatted value like 0.2f, when ch1='f'
                // Чтобы пропустить числа и точку перед 'f'
                while((ch1 = token[j++]) <= ASCII_NUMBERS) {
                }
                // loop ends
                // for integers
                if(ch1 == 'i' || ch1 == 'd' || ch1 == 'u' || ch1 == 'h') {
                    fprintf(loger_fd, token, va_arg(ptr, int));
                }
                // for characters
                else if(ch1 == 'c') {
                    fprintf(loger_fd, token, va_arg(ptr, int));
                }
                // for float values
                else if(ch1 == 'f') {
                    fprintf(loger_fd, token, va_arg(ptr, double));
                } else if(ch1 == 'l') {
                    char ch2 = token[2];

                    // for long int
                    if(ch2 == 'u' || ch2 == 'd' || ch2 == 'i') {
                        fprintf(loger_fd, token, va_arg(ptr, long));
                    }

                    // for double
                    else if(ch2 == 'f') {
                        fprintf(loger_fd, token, va_arg(ptr, double));
                    }
                } else if(ch1 == 'L') {
                    char ch2 = token[2];

                    // for long long int
                    if(ch2 == 'u' || ch2 == 'd' || ch2 == 'i') {
                        fprintf(loger_fd, token, va_arg(ptr, long long));
                    }

                    // for long double
                    else if(ch2 == 'f') {
                        fprintf(loger_fd, token, va_arg(ptr, long double));
                    }
                }

                // for strings
                else if(ch1 == 's') {
                    fprintf(loger_fd, token, va_arg(ptr, char*));
                }

                // print the whole token
                // if no case is matched
                else {
                    fprintf(loger_fd, "%s", token);
                }
            }
        }
    }

    // ending traversal
    va_end(ptr);
    fprintf(loger_fd, "\n");
    fflush(loger_fd);
    pthread_mutex_unlock(&write_log_mutex);
    return 1;
}

void logger_cleanup() {
    fclose(loger_fd);
    pthread_mutex_destroy(&write_log_mutex);
}