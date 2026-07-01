#include "network.h"

int connect_to_server(int port, char* addr) {
    int socketfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = inet_addr(addr);

    if(connect(socketfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Server is unavailable\n");
        close(socketfd);
        return -1;
    }
    char answer_buffer[ANSWER_BUFFER_SIZE];
    int buffer_size = ANSWER_BUFFER_SIZE;
    int read_return = recieve_data(socketfd, answer_buffer, &buffer_size);
    if(read_return <= 0) {
        close(socketfd);
        perror("Recieve error:");
        return -1;
    }
    answer_buffer[read_return] = '\0';
    if(strcmp(answer_buffer, TOOMANY_STR) == 0) {
        close(socketfd);
        printf("Server refused connection: Too many clients\n");
        return -1;
    } else if(strcmp(answer_buffer, ACK_STR) == 0) {
        log_message(INFO, "Get acknowledge from server");
        return socketfd;
    }
    printf("Didn't get server acknowledge\n");
    close(socketfd);
    return -1;
}

int server_init(int port) {
    int socketfd = socket(AF_INET, SOCK_STREAM, 0);
    if(socketfd < 0) {
        perror("ERROR opening socket");
        log_message(ERROR, "Error opening socket");
        return -1;
    }
    log_message(INFO, "Get socket");
    struct sockaddr_in serv_addr;
    bzero((char*)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY; // сервер принимает подключения на все IP-адреса
    serv_addr.sin_port = htons(port);
    log_message(INFO, "Binding address for server");
    int opt = 1;
    setsockopt(socketfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if(bind(socketfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        log_message(ERROR, "Error on binding");
        close(socketfd);
        return -1;
    }
    listen(socketfd, MAX_CLIENT_COUNT);
    return socketfd;
}

int send_data(int sockfd, char* data, int data_size) {
    int write_bytes = write(sockfd, data, data_size);
    if(write_bytes < 0) {
        log_message(ERROR, "Error write to socket");
        return -1;
    }
    return write_bytes;
}

int recieve_data(int sockfd, char* data, int* data_size) {
    int read_bytes = read(sockfd, data, *data_size);
    if(read_bytes < 0) {
        log_message(ERROR, "Error read from socket");
        return -1;
    }
    return read_bytes;
}

int encrypt_and_send_data(int sockfd, char* data, int data_size, BlockCrypto* block_crypto) {
    if(!data || data_size <= 0 || !block_crypto) {
        log_message(ERROR, "Invalid input parameters");
        return -1;
    }

    EncryptedBlock* block = encrypt_single_block(block_crypto, (unsigned char*)data, data_size);
    if(!block) {
        log_message(ERROR, "Encryption failed");
        return -1;
    }

    ssize_t write_bytes = write(sockfd, &(block->length), sizeof(size_t));
    if(write_bytes != sizeof(size_t)) {
        log_message(ERROR, "Error writing length to socket");
        free(block->data);
        free(block);
        return -1;
    }

    write_bytes = write(sockfd, block->iv, AES_IV_SIZE);
    if(write_bytes != AES_IV_SIZE) {
        log_message(ERROR, "Error writing IV to socket");
        free(block->data);
        free(block);
        return -1;
    }
    write_bytes = write(sockfd, block->data, block->length);
    if(write_bytes <= 0) {
        log_message(ERROR, "Error writing data to socket");
        free(block->data);
        free(block);
        return -1;
    }
    free(block->data);
    free(block);
    return write_bytes;
}

int recieve_decrypted_data(int sockfd, char** data, int* raw_data_size, BlockCrypto* block_crypto) {
    if(!data || !raw_data_size || !block_crypto) {
        log_message(ERROR, "Invalid input parameters");
        return -1;
    }

    size_t total_length;
    ssize_t read_bytes = read(sockfd, &total_length, sizeof(size_t));
    if(read_bytes != sizeof(size_t)) {
        log_message(ERROR, "Error reading length from socket");
        return -1;
    }

    unsigned char iv[AES_IV_SIZE];
    read_bytes = read(sockfd, iv, AES_IV_SIZE);
    if(read_bytes != AES_IV_SIZE) {
        log_message(ERROR, "Error reading IV from socket");
        return -1;
    }

    unsigned char* encrypted_data = malloc(total_length);
    if(!encrypted_data) {
        log_message(ERROR, "Memory allocation failed");
        return -1;
    }

    read_bytes = recv(sockfd, encrypted_data, total_length, MSG_WAITALL);
    if(read_bytes <= 0) {
        log_message(ERROR, "Error reading data from socket");
        free(encrypted_data);
        return -1;
    }

    EncryptedBlock encrypted_block;
    encrypted_block.data = encrypted_data;
    memcpy(encrypted_block.iv, iv, AES_IV_SIZE);
    encrypted_block.length = total_length;

    size_t decrypted_length;
    *data = (char*)decrypt_single_block(block_crypto, &encrypted_block, &decrypted_length);
    free(encrypted_data);
    if(*data == NULL) {
        log_message(ERROR, "Decryption failed");
        return -1;
    }

    *raw_data_size = decrypted_length;
    return decrypted_length;
}