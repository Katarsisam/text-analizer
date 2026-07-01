#include "analyzer.h"
#include "checksum.h"
#include "common.h"
#include "hashtable.h"
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

#define SERVER_PORT 51000
#define MAX_CLIENT_COUNT 10
#define ACK_STR "ACK\0"
#define TOOMANY_STR "TOOMANY\0"

extern int shutdown_server;

extern pthread_mutex_t storage_mutex;
extern int active_clients;
extern pthread_mutex_t client_count_mutex;

void run_server(int);
void handle_client(int);
void safe_exit(int);
void checksum_analyze(AnalysisResult* result, ChecksumContext* context);
char* result_to_string(AnalysisResult result);