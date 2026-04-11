#include <stdio.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {AF_INET, htons(8082), INADDR_ANY};
    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 1);

    int client_sock = accept(server_fd, NULL, NULL);
    unsigned char buffer[4];
    recv(client_sock, buffer, 4, 0);

    unsigned int sum = 0;
    for (int i = 0; i < 4; i++) {
        sum += buffer[i];
        if (sum > 255) sum = (sum & 0xFF) + 1;
    }

    if (sum == 0xFF) printf("Result: Data Error-free\n"); // 
    else printf("Result: Data Corrupted\n"); // 

    close(client_sock); close(server_fd);
    return 0;
}