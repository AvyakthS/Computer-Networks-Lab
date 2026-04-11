#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8082
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    time_t current_time;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr));
    printf("Time Server active...\n");

    while(1) {
        // Wait for client request [cite: 96]
        int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, MSG_WAITALL, 
                        (struct sockaddr *)&client_addr, &addr_len);
        buffer[n] = '\0';
        printf("Received request: %s\n", buffer);

        // Get current system time [cite: 98]
        time(&current_time);
        char *time_str = ctime(&current_time); // 

        // Send time to client [cite: 104]
        sendto(sockfd, (const char *)time_str, strlen(time_str), MSG_CONFIRM, 
               (const struct sockaddr *)&client_addr, addr_len);
    }
    return 0;
}