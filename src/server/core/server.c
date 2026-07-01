#include "server.h"
#define INT_BUFFER_SIZE 15

HashSet* checksum_storage;
int shutdown_server = 0;
int active_clients = 0;

pthread_mutex_t storage_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t client_count_mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int client_socket;
    struct sockaddr_in client_addr;
} client_data_t;

static void skeleton_daemon();

int main() {
    logger_init("logs.log");
    checksum_storage = hashset_init();
    log_message(INFO, "Storage init");
    signal(SIGPIPE, SIG_IGN);
    int server_socket = server_init(SERVER_PORT);
    if(server_socket < 0) {
        exit(EXIT_FAILURE);
    }

    run_server(server_socket);
    logger_cleanup();
    return EXIT_SUCCESS;
}

void safe_exit(int sig) {
    if(sig == SIGINT || sig == SIGTERM) {
        shutdown_server = 1;
    }
}

int recieve_crypto_key(int client_socket, BlockCrypto** block_crypto) {
    unsigned char key[AES_KEY_SIZE];
    int key_size = AES_KEY_SIZE;
    int read_bytes = recieve_data(client_socket, (char*)key, &key_size);
    log_message(INFO, "Recieved key from client.");
    *block_crypto = create_crypto_system(BUFFER_SIZE, key);
    return read_bytes;
}

void* client_handler(void* arg) {
    client_data_t* data = (client_data_t*)arg;
    int client_socket = data->client_socket;
    struct sockaddr_in client_addr = data->client_addr;

    free(data);

    handle_client(client_socket);

    log_message(INFO, "Client %s disconnected",
                (char*)inet_ntoa(client_addr.sin_addr));

    pthread_mutex_lock(&client_count_mutex);
    active_clients--;
    pthread_mutex_unlock(&client_count_mutex);

    close(client_socket);
    return NULL;
}

void run_server(int server_socket) {

    log_message(INFO, "Server started.");
    printf("Server started\n");
    skeleton_daemon();
    struct sigaction action;
    action.sa_handler = safe_exit;
    action.sa_flags = 0;
    sigemptyset(&action.sa_mask);
    sigaction(SIGINT, &action, NULL);
    sigaction(SIGTERM, &action, NULL);

    log_message(INFO, "Server is running");

    struct sockaddr_in cli_addr;
    socklen_t clilen = sizeof(cli_addr);

    while(!shutdown_server) {
        log_message(INFO, "Ready for new client");

        int client_socket = accept(server_socket, (struct sockaddr*)&cli_addr, &clilen);
        if(shutdown_server) {
            close(server_socket);
            return;
        }
        if(client_socket <= 0) {
            log_message(ERROR, "Error to accept");
            if(shutdown_server) {
                log_message(INFO, "Shutdown server");
                break;
            }
            continue;
        }

        log_message(INFO, "Client with address: %s connected!",
                    (char*)inet_ntoa(cli_addr.sin_addr));

        pthread_mutex_lock(&client_count_mutex);
        if(active_clients >= MAX_CLIENT_COUNT) {
            send_data(client_socket, TOOMANY_STR, strlen(TOOMANY_STR) + 1);
            log_message(WARNING,
                        "Client with address: %s refused connection(too many clients)",
                        (char*)inet_ntoa(cli_addr.sin_addr));
            pthread_mutex_unlock(&client_count_mutex);
            close(client_socket);
            continue;
        }
        active_clients++;
        pthread_mutex_unlock(&client_count_mutex);

        send_data(client_socket, ACK_STR, strlen(ACK_STR) + 1);

        client_data_t* client_data = malloc(sizeof(client_data_t));
        client_data->client_socket = client_socket;
        client_data->client_addr = cli_addr;

        pthread_t thread_id;
        if(pthread_create(&thread_id, NULL, client_handler, client_data) != 0) {
            log_message(ERROR, "Failed to create thread");
            free(client_data);

            pthread_mutex_lock(&client_count_mutex);
            active_clients--;
            pthread_mutex_unlock(&client_count_mutex);

            close(client_socket);
            continue;
        }

        pthread_detach(thread_id);
    }

    close(server_socket);
}

void handle_client(int client_socket) {
    char* buffer;
    int buffer_size = BUFFER_SIZE;
    int is_client_connected = 1;
    int read_return;
    BlockCrypto* block_crypto;
    recieve_crypto_key(client_socket, &block_crypto);
    AnalysisResult result;
    AnalysisContext analysis_ctx;
    ChecksumContext* context;
    int bytes_total = 0;
    do {
        init_analysis_result(&result);
        init_analysis_context_result(&analysis_ctx);
        context = checksum_init();
        do {
            read_return = recieve_decrypted_data(client_socket, &buffer, &buffer_size, block_crypto);
            if(read_return == -1) {
                log_message(ERROR, "Error to read from socket");
                break;
            }

            if(read_return > 0) {
                if(strcmp(buffer, END_OF_FILE_OR_STR) == 0) {
                    log_message(INFO, "Get end of file or str");
                    bytes_total += read_return;
                    read_return = 0;
                } else if(strcmp(&buffer[read_return - (strlen(END_OF_FILE_OR_STR) + 1)], END_OF_FILE_OR_STR) == 0) {
                    analyze_text_block((unsigned char*)buffer, read_return - sizeof(END_OF_FILE_OR_STR), &result, false, &analysis_ctx);
                    checksum_update(context, (unsigned char*)buffer, read_return - sizeof(END_OF_FILE_OR_STR));
                    bytes_total += read_return;
                    read_return = 0;
                } else if(strcmp(buffer, "exit\0") == 0) {
                    log_message(INFO, "Recieved exit from client.");
                    is_client_connected = 0;
                    bytes_total += read_return;
                    read_return = 0;
                    checksum_free(context);
                    free_crypto_system(block_crypto);
                    free(buffer);
                    return;
                } else {
                    analyze_text_block((unsigned char*)buffer, read_return, &result, false, &analysis_ctx);
                    checksum_update(context, (unsigned char*)buffer, read_return);
                    bytes_total += read_return;
                }
            }
            free(buffer);
        } while(read_return > 0);
        log_message(INFO, "Total bytes read: %d", bytes_total);
        analyze_text_block((unsigned char*)buffer, read_return, &result, true, &analysis_ctx);

        pthread_mutex_lock(&storage_mutex);
        checksum_analyze(&result, context);
        pthread_mutex_unlock(&storage_mutex);

        checksum_free(context);

        char* output_json = result_to_string(result);
        if(output_json == NULL) {
            break;
        }
        log_message(INFO, "Sending json to client");

        int send_size = send_data(client_socket, output_json, strlen(output_json));
        if(send_size == -1) {
            log_message(ERROR, "Error to write to socket");
            break;
        }
        free(output_json);
        read_return = 1;
    } while(is_client_connected);
    free_crypto_system(block_crypto);
}

void checksum_analyze(AnalysisResult* result, ChecksumContext* context) {
    unsigned char final_hash[SHA256_DIGEST_LENGTH];
    if(checksum_finalize(context, final_hash) == -1) {
        log_message(ERROR, "Checksum calculation failed.");
        return;
    }
    result->is_duplicated = (bool)checksum_check(checksum_storage, final_hash);
    if(!result->is_duplicated) {
        if(checksum_store(checksum_storage, final_hash) == -1) {
            log_message(ERROR, "Checksum saving failed.");
            return;
        }
    }
}

char* result_to_string(AnalysisResult result) {
    json_t* json_response = json_create();
    json_add_bool(json_response, "is_duplicated", result.is_duplicated);
    json_add_int(json_response, "words_total", (int)result.words);
    char chars_as_str[INT_BUFFER_SIZE];
    snprintf(chars_as_str, INT_BUFFER_SIZE, "%zu", result.characters);
    json_add_string(json_response, "characters_total", chars_as_str);
    json_add_int(json_response, "sentences_total", (int)result.sentences);
    char* output_json = json_to_string(json_response);
    log_message(INFO, "Resulted json: %s", output_json);
    json_free(json_response);
    return output_json;
}

static void skeleton_daemon() {
    pid_t pid;
    pid = fork();

    if(pid < 0)
        exit(EXIT_FAILURE);

    if(pid > 0)
        exit(EXIT_SUCCESS);

    if(setsid() < 0)
        exit(EXIT_FAILURE);

    signal(SIGCHLD, SIG_IGN);
    signal(SIGHUP, SIG_IGN);

    pid = fork();

    if(pid < 0)
        exit(EXIT_FAILURE);

    if(pid > 0)
        exit(EXIT_SUCCESS);

    umask(0);
    chdir("/");
}