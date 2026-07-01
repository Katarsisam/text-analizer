#include "block_crypto.h"
#include "logger.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENT_COUNT 10
#define ACK_STR "ACK\0"
#define TOOMANY_STR "TOOMANY\0"
#define ANSWER_BUFFER_SIZE 1024

int connect_to_server(int, char*);
int server_init(int);
int send_data(int, char*, int);
int recieve_data(int, char*, int*);
int recieve_decrypted_data(int sockfd, char** data, int* raw_data_size, BlockCrypto* block_crypto);
int encrypt_and_send_data(int sockfd, char* data, int data_size, BlockCrypto* block_crypto);