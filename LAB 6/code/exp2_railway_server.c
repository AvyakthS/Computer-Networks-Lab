#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

void crc_division(char *temp, char *gen, char *rem) {
    int n = strlen(gen);
    for (int i = 0; i <= strlen(temp) - n; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < n; j++) {
                temp[i+j] = (temp[i+j] == gen[j]) ? '0' : '1';
            }
        }
    }
    strncpy(rem, temp + (strlen(temp) - n + 1), n - 1);
    rem[n-1] = '\0';
}

int main() {
    char data[] = "1011101"; // 
    char gen[] = "1101";    // 
    char temp[20], rem[5], frame[20];

    // Prepare frame: data + zeros
    sprintf(temp, "%s000", data);
    crc_division(temp, gen, rem);
    sprintf(frame, "%s%s", data, rem);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr = {AF_INET, htons(8081), inet_addr("127.0.0.1")};

    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    send(sock, frame, strlen(frame), 0);
    printf("Client: Sent Frame with CRC bits: %s\n", frame);

    close(sock);
    return 0;
}