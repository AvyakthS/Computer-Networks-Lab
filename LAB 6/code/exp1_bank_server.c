#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sock;
    struct sockaddr_in server;
    char *message = "10101100101"; // Data from problem statement 

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    // Connect to remote ATM server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        puts("Connection failed");
        return 1;
    }

    // Send encoded data 
    if (send(sock, message, strlen(message), 0) < 0) {
        puts("Send failed");
        return 1;
    }

    printf("Bank Server: Sent Hamming encoded data: %s\n", message);
    close(sock);
    return 0;
}