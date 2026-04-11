#include <stdio.h>
#include <string.h>

// Function to perform XOR division
void performXOR(char *dividend, const char *divisor, int dataLen, int genLen) {
    // We only perform XOR if the current bit is '1'
    for (int i = 0; i <= dataLen - genLen; i++) {
        if (dividend[i] == '1') {
            for (int j = 0; j < genLen; j++) {
                // XOR logic: same bits = '0', different bits = '1'
                dividend[i + j] = (dividend[i + j] == divisor[j]) ? '0' : '1';
            }
        }
    }
}

int main() {
    char data[1024], generator[128], temp[1152], codeword[1152];
    int dataLen, genLen;

    printf("--- Cyclic Redundancy Check (CRC) Tool ---\n");

    // 1. Inputs
    printf("Enter binary data stream: ");
    scanf("%s", data);
    printf("Enter generator polynomial (e.g., 1101): ");
    scanf("%s", generator);

    dataLen = strlen(data);
    genLen = strlen(generator);

    // 2. Prepare the dividend: Data + (genLen - 1) zeros
    strcpy(temp, data);
    for (int i = 0; i < genLen - 1; i++) {
        temp[dataLen + i] = '0';
    }
    temp[dataLen + genLen - 1] = '\0';

    printf("\n[SENDER] Appending %d zeros: %s\n", genLen - 1, temp);

    // 3. Calculate Remainder
    char dividendCopy[1152];
    strcpy(dividendCopy, temp);
    performXOR(dividendCopy, generator, strlen(temp), genLen);

    // The CRC bits are the last (genLen - 1) bits of the division result
    char crc[128];
    strncpy(crc, &dividendCopy[dataLen], genLen - 1);
    crc[genLen - 1] = '\0';

    printf("[SENDER] Calculated CRC (Remainder): %s\n", crc);
    
    // Construct codeword
    strcpy(codeword, data);
    strcat(codeword, crc);
    printf("[SENDER] Final Codeword to transmit: %s\n", codeword);

    // 4. Receiver Side Verification
    printf("\n--------------------------------------------\n");
    char received[1152];
    printf("[RECEIVER] Enter the received codeword: ");
    scanf("%s", received);

    performXOR(received, generator, strlen(received), genLen);

    // Check if the remainder is all zeros
    int error = 0;
    for (int i = strlen(received) - (genLen - 1); i < strlen(received); i++) {
        if (received[i] == '1') {
            error = 1;
            break;
        }
    }

    printf("\n--- Verification Report ---\n");
    if (!error) {
        printf("RESULT: Success! No errors detected. The remainder is zero.\n");
    } else {
        printf("RESULT: ERROR! Corrupted data detected. Non-zero remainder found.\n");
    }

    return 0;
}