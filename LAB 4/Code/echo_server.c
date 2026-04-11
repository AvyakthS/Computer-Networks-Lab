#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8081
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0); // [cite: 51]
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr)); // [cite: 53]

    printf("Echo Server listening on port %d...\n", PORT);

    while(1) { // Keep server running
        // Receive message [cite: 55]
        int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, MSG_WAITALL, 
                        (struct sockaddr *)&client_addr, &addr_len);
        buffer[n] = '\0';
        printf("Client: %s\n", buffer); // [cite: 57]

        // Send same message back [cite: 59]
        sendto(sockfd, (const char *)buffer, strlen(buffer), MSG_CONFIRM, 
               (const struct sockaddr *)&client_addr, addr_len);
        printf("Echoed back.\n");
    }
    return 0;
}