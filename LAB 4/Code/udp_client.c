#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd;
    char *message = "Hello from Linux Mint!";
    struct sockaddr_in server_addr;

    // 3. Client creates socket [cite: 10]
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // 4. Client sends message [cite: 11]
    sendto(sockfd, (const char *)message, strlen(message), MSG_CONFIRM, 
           (const struct sockaddr *)&server_addr, sizeof(server_addr));
    
    printf("Message sent.\n");

    close(sockfd);
    return 0;
}