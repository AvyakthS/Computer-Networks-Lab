#include <stdio.h>
#include <arpa/inet.h>
#include <unistd.h>

unsigned char calculate_checksum(unsigned char *d, int n) {
    unsigned int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += d[i];
        if (sum > 255) sum = (sum & 0xFF) + 1; // Carry wrap-around
    }
    return (unsigned char)~sum; // 1's complement [cite: 53]
}

int main() {
    unsigned char data[3] = {0xAC, 0xD3, 0x99}; // [cite: 52]
    unsigned char checksum = calculate_checksum(data, 3);
    unsigned char packet[4] = {data[0], data[1], data[2], checksum};

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {AF_INET, htons(8082), inet_addr("127.0.0.1")};

    connect(sock, (struct sockaddr*)&addr, sizeof(addr));
    send(sock, packet, 4, 0);
    printf("Client: Sent Blocks and Checksum (0x%02X)\n", checksum);

    close(sock);
    return 0;
}