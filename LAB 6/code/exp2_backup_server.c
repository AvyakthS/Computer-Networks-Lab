#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {AF_INET, htons(8081), INADDR_ANY};
    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 1);

    int client_sock = accept(server_fd, NULL, NULL);
    char buffer[20] = {0}, gen[] = "1101";
    recv(client_sock, buffer, 20, 0);
    printf("Server: Received Frame: %s\n", buffer);

    // Perform CRC Check
    for (int i = 0; i <= strlen(buffer) - strlen(gen); i++) {
        if (buffer[i] == '1') {
            for (int j = 0; j < strlen(gen); j++)
                buffer[i+j] = (buffer[i+j] == gen[j]) ? '0' : '1';
        }
    }

    int error = 0;
    for (int i = 0; i < strlen(buffer); i++) if (buffer[i] == '1') error = 1;

    if (error) printf("Result: Data Rejected (Remainder non-zero)\n"); // [cite: 36, 42]
    else printf("Result: Data Accepted\n"); // [cite: 42]

    close(client_sock); close(server_fd);
    return 0;
}