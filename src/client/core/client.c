#include "client.h"
#include "console_output.h"
#include "stdin_file_io.h"

int client_socket = 0;
BlockCrypto* block_crypto;

int main() {
    signal(SIGPIPE, SIG_IGN);
    signal(SIGINT, send_n_exit);
    client_socket = connect_to_server(SERVER_PORT, SERVER_ADDRESS);
    if(send_crypto_key(&block_crypto) < 0) {
        exit(EXIT_FAILURE);
    }
    if(client_socket < 0) {
        exit(EXIT_FAILURE);
    }
    talk_with_server(client_socket);
    free_crypto_system(block_crypto);
    close(client_socket);
    exit(EXIT_SUCCESS);
}

int send_crypto_key(BlockCrypto** block_crypto) {
    unsigned char key[AES_KEY_SIZE];
    generate_random_key(key, AES_KEY_SIZE);
    *block_crypto = create_crypto_system(BUFFER_SIZE, key);
    return send_data(client_socket, (char*)key, AES_KEY_SIZE);
}

void send_n_exit(int sig) {
    if(sig == SIGINT) {
        encrypt_and_send_data(client_socket, "exit", strlen("exit") + 1, block_crypto);
        free_crypto_system(block_crypto);
        close(client_socket);
        exit(EXIT_SUCCESS);
    }
}

void talk_with_server(int client_socket) {
    char console_buffer[BUFFER_SIZE];
    sigset_t mask, oldmask;

    sigemptyset(&mask);
    sigaddset(&mask, SIGINT);
    do {
        printf(">");
        if(fgets(console_buffer, BUFFER_SIZE, stdin) != NULL) {
            if(strcmp(console_buffer, "exit\n") == 0) {
                encrypt_and_send_data(client_socket, "exit", strlen("exit") + 1, block_crypto);
                break;
            } else if(strncmp(console_buffer, "-f ", OFFSET) == 0) { // Чтение файла
                for(int i = 0; i < BUFFER_SIZE; i++) {               // Убираем \n из имени файла
                    if(console_buffer[i] == '\n') {
                        console_buffer[i] = '\0';
                        break;
                    }
                }
                // Блокируем SIGINT
                sigprocmask(SIG_BLOCK, &mask, &oldmask);
                if(read_file_blocks(&console_buffer[OFFSET], client_socket, block_crypto) ==
                   0) { // Если файл успешно прочитан,
                        // то досылаем спец символ конца файла
                    encrypt_and_send_data(client_socket, END_OF_FILE_OR_STR,
                                          strlen(END_OF_FILE_OR_STR) + 1, block_crypto);
                } else {
                    if(errno == EPIPE || errno == ECONNRESET) {
                        printf("Server become unavailable\n");
                        return;
                    }
                    sigprocmask(SIG_SETMASK, &oldmask, NULL);
                    continue;
                }
                // Разблокируем SIGINT
                sigprocmask(SIG_SETMASK, &oldmask, NULL);
            } else { // Читаем из stdin
                // Блокируем SIGINT
                sigprocmask(SIG_BLOCK, &mask, &oldmask);
                if(read_stdin_blocks(client_socket, block_crypto) ==
                   0) { // Если stdin успешно прочитан
                        //  то досылаем спец символ
                    encrypt_and_send_data(client_socket, END_OF_FILE_OR_STR,
                                          strlen(END_OF_FILE_OR_STR) + 1, block_crypto);
                } else {
                    sigprocmask(SIG_SETMASK, &oldmask, NULL);
                    if(errno == EPIPE || errno == ECONNRESET) {
                        printf("Server become unavailable\n");
                        return;
                    }
                    clearerr(stdin);
                    continue;
                }
                // Разблокируем SIGINT
                sigprocmask(SIG_SETMASK, &oldmask, NULL);
            }
            char result_buffer[BUFFER_SIZE];
            int buffer_size = BUFFER_SIZE;
            recieve_data(client_socket, result_buffer, &buffer_size);
            json_to_console(result_buffer);
        }
        clearerr(stdin);
    } while(1);
}