#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <math.h>

int main() {
    int socket_desc, client_sock, c;
    struct sockaddr_in server, client;
    char client_message[20];

    // Create socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind
    bind(socket_desc, (struct sockaddr *)&server, sizeof(server));
    listen(socket_desc, 3);

    printf("ATM Server: Waiting for incoming data...\n");
    c = sizeof(struct sockaddr_in);
    client_sock = accept(socket_desc, (struct sockaddr *)&client, (socklen_t *)&c);

    // Receive the encoded data [cite: 13]
    recv(client_sock, client_message, 20, 0);
    printf("ATM Server: Received Data: %s\n", client_message);

    int n = strlen(client_message);
    int error_pos = 0;

    // Recalculate parity bits for positions 1, 2, 4, 8 [cite: 14]
    for (int i = 0; i < 4; i++) {
        int parity_val = 0;
        int bit_pos = (1 << i); // 2^0, 2^1, 2^2, 2^3
        
        for (int j = 1; j <= n; j++) {
            if (j & bit_pos) {
                parity_val ^= (client_message[j - 1] - '0');
            }
        }
        if (parity_val != 0) {
            error_pos += bit_pos;
        }
    }

    // Detect and Correct [cite: 15, 16]
    if (error_pos == 0) {
        printf("Result: No error detected in transmission.\n");
    } else {
        printf("Result: Error detected at bit position: %d\n", error_pos);
        // Correct the error automatically [cite: 24]
        client_message[error_pos - 1] = (client_message[error_pos - 1] == '0') ? '1' : '0';
        printf("Corrected Data: %s\n", client_message); // [cite: 17, 25]
    }

    close(client_sock);
    close(socket_desc);
    return 0;
}