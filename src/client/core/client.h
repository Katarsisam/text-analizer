#include "common.h"
#include <fcntl.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#define SERVER_PORT 51000
#define SERVER_ADDRESS "127.0.0.1"
#define OFFSET 3

int send_crypto_key(BlockCrypto** block_crypto);
void send_file(int, char*);
void talk_with_server(int);
void send_n_exit(int);