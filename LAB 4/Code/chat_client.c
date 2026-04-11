#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8083
#define BUFFER_SIZE 2048

int sockfd = 0;
char name[32];

// Thread to send messages [cite: 166]
void *send_msg_handler(void *arg) {
    char buffer[BUFFER_SIZE] = {};
    char message[BUFFER_SIZE + 32] = {};

    while(1) {
        fgets(buffer, BUFFER_SIZE, stdin); // Read input [cite: 159]
        sprintf(message, "%s: %s", name, buffer);
        send(sockfd, message, strlen(message), 0);
        memset(buffer, 0, BUFFER_SIZE);
        memset(message, 0, BUFFER_SIZE + 32);
    }
}

// Thread to receive messages [cite: 167]
void *recv_msg_handler(void *arg) {
    char message[BUFFER_SIZE] = {};
    while(1) {
        int receive = recv(sockfd, message, BUFFER_SIZE, 0); // [cite: 162]
        if (receive > 0) {
            printf("%s", message);
            memset(message, 0, BUFFER_SIZE);
        } else if (receive == 0) {
            break;
        }
    }
}

int main() {
    struct sockaddr_in server_addr;

    printf("Enter your name: ");
    fgets(name, 32, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    // 1. Create TCP Socket [cite: 154]
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // 2. Connect to server [cite: 156]
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("ERROR: connect\n");
        return EXIT_FAILURE;
    }

    send(sockfd, name, 32, 0); // Send name first

    pthread_t send_msg_thread;
    pthread_t recv_msg_thread;

    // 5. Parallel execution for send/receive [cite: 165]
    if(pthread_create(&send_msg_thread, NULL, (void *) send_msg_handler, NULL) != 0){
        printf("ERROR: pthread\n");
        return EXIT_FAILURE;
    }

    if(pthread_create(&recv_msg_thread, NULL, (void *) recv_msg_handler, NULL) != 0){
        printf("ERROR: pthread\n");
        return EXIT_FAILURE;
    }

    while (1){
        // Main loop can sleep, work is done in threads
        sleep(1);
    }

    close(sockfd);
    return EXIT_SUCCESS;
}