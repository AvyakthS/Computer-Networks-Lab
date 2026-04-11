#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8082
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    char *request = "TIME_REQUEST"; // [cite: 111]
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;
    socklen_t addr_len = sizeof(server_addr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Send request
    sendto(sockfd, (const char *)request, strlen(request), MSG_CONFIRM, 
           (const struct sockaddr *)&server_addr, sizeof(server_addr));

    // Receive server response [cite: 112]
    int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, MSG_WAITALL, 
                     (struct sockaddr *)&server_addr, &addr_len);
    buffer[n] = '\0';
    
    printf("Server Time: %s", buffer); // [cite: 114]
    close(sockfd);
    return 0;
}