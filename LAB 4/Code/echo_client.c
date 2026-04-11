#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8081
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    char *msg = "Echo this!";
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;
    socklen_t addr_len = sizeof(server_addr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0); // [cite: 63]

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY; // [cite: 65]

    sendto(sockfd, (const char *)msg, strlen(msg), MSG_CONFIRM, 
           (const struct sockaddr *)&server_addr, sizeof(server_addr)); // [cite: 67]
    
    // Wait for echoed message [cite: 69]
    int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, MSG_WAITALL, 
                     (struct sockaddr *)&server_addr, &addr_len);
    buffer[n] = '\0';
    
    printf("Server Echoed: %s\n", buffer); // [cite: 70]

    close(sockfd);
    return 0;
}