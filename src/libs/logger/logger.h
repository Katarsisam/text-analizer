#ifndef LOGGER_H
#define LOGGER_H
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

enum log_level {
    INFO,
    WARNING,
    ERROR
};

#define ASCII_NUMBERS '9'

int logger_init(char*);
int log_message(enum log_level, char*, ...);
void logger_cleanup();
#endif