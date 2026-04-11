#include <stdio.h>
#include <string.h>
#include <stdint.h>

uint16_t calculateChecksum(char *data) {
    uint32_t sum = 0;
    int len = strlen(data);

    for (int i = 0; i < len; i += 2) {
        uint16_t word;

        if (i + 1 < len) {
            word = (data[i] << 8) + data[i + 1];
        }
        else {
            word = (data[i] << 8);
        }

        sum += word;

        if (sum & 0xFFFF0000) {
            sum = (sum & 0xFFFF) + 1;
        }
    }

    return (uint16_t)~sum;
}

int main() {
    char senderData[1024];
    char receiverData[1024];

    uint16_t sentChecksum, receivedChecksum;

    printf("\n----- Checksum Error Detection System -----\n");

    printf("\n[SENDER] Enter the data string to send: ");
    scanf("%s", senderData);

    sentChecksum = calculateChecksum(senderData);

    printf("[SENDER] Calculated Checksum: 0x%04X\n", sentChecksum);

    printf("\n--------------------------------------------\n");

    printf("\n[RECEIVER] Enter the data received: ");
    scanf("%s", receiverData);
    printf("[RECEIVER] Enter the checksum received (hex format, e.g., F2A1): ");
    scanf("%hx", &receivedChecksum);

    printf("\n--------------------------------------------\n");

    uint16_t verification = calculateChecksum(receiverData);

    printf("\n[VERIFICATION REPORT]\n");

    if (verification == sentChecksum) {
        printf("\nRESULT:    Success! No errors detected in transmission.\n\n");
    }
    else {
        printf("\nRESULT:    Error! The data has been corrupted or tampered with.");
        printf("\nExpected: 0x%04X    |    Received: 0x%04X\n\n", sentChecksum, verification);
    }

    return 0;
}