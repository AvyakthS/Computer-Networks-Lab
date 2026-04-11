#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8083
#define MAX_CLIENTS 10
#define BUFFER_SIZE 2048

// Structure to keep track of clients
typedef struct {
    struct sockaddr_in address;
    int sockfd;
    int uid;
} client_t;

client_t *clients[MAX_CLIENTS];
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

// Add client to queue
void queue_add(client_t *cl){
    pthread_mutex_lock(&clients_mutex);
    for(int i=0; i < MAX_CLIENTS; ++i){
        if(!clients[i]){
            clients[i] = cl;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

// Remove client from queue [cite: 152]
void queue_remove(int uid){
    pthread_mutex_lock(&clients_mutex);
    for(int i=0; i < MAX_CLIENTS; ++i){
        if(clients[i]){
            if(clients[i]->uid == uid){
                clients[i] = NULL;
                break;
            }
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

// Broadcast message to all clients [cite: 147]
void send_message(char *s, int uid){
    pthread_mutex_lock(&clients_mutex);
    for(int i=0; i<MAX_CLIENTS; ++i){
        if(clients[i]){
            if(clients[i]->uid != uid){ // Optional: Do not send back to sender [cite: 149]
                if(write(clients[i]->sockfd, s, strlen(s)) < 0){
                    perror("Write to descriptor failed");
                    break;
                }
            }
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

// Thread function to handle client communication [cite: 142]
void *handle_client(void *arg){
    char buffer[BUFFER_SIZE];
    char name[32];
    int leave_flag = 0;
    client_t *cli = (client_t *)arg;

    // Receive message [cite: 146]
    int receive = recv(cli->sockfd, name, 32, 0);
    if (receive > 0){
        strcpy(buffer, name);
        strcat(buffer, " has joined\n");
        printf("%s", buffer);
        send_message(buffer, cli->uid);
    } 

    while(1){
        if (leave_flag) break;
        int receive = recv(cli->sockfd, buffer, BUFFER_SIZE, 0);
        if (receive > 0){
            if(strlen(buffer) > 0){
                send_message(buffer, cli->uid); // Broadcast
                // Print locally on server as well
                printf("%s", buffer);
            }
        } else {
            leave_flag = 1;
        }
        memset(buffer, 0, BUFFER_SIZE);
    }
    
    close(cli->sockfd);
    queue_remove(cli->uid);
    free(cli);
    pthread_detach(pthread_self());
    return NULL;
}

int main(){
    int listenfd = 0, connfd = 0;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    pthread_t tid;

    // 1. Create TCP socket [cite: 131]
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // 2. Bind and Listen [cite: 133, 136]
    bind(listenfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    listen(listenfd, 10); // [cite: 138]

    printf("Chat Server Started on port %d...\n", PORT);

    int uid = 0;
    while(1){
        socklen_t clilen = sizeof(cli_addr);
        // 4. Accept multiple clients [cite: 141]
        connfd = accept(listenfd, (struct sockaddr*)&cli_addr, &clilen);

        client_t *cli = (client_t *)malloc(sizeof(client_t));
        cli->address = cli_addr;
        cli->sockfd = connfd;
        cli->uid = uid++;

        queue_add(cli);
        // 5. Create new thread for client [cite: 143]
        pthread_create(&tid, NULL, &handle_client, (void*)cli);
    }
    return 0;
}