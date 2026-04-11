#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Function to validate if the input string is actually binary
bool isValidBinary(char data[]) {
    for (int i = 0; i < strlen(data); i++) {
        if (data[i] != '0' && data[i] != '1') {
            return false;
        }
    }
    return true;
}

int main() {
    char data[1024];
    int onesCount = 0;

    printf("\n----- Error Detection: Parity Bit Generator -----\n");
    printf("\nEnter your binary data stream (e.g., 101101): ");
    scanf("%s", data);

    if (!isValidBinary(data)) {
        printf("\n[!] Error: Invalid input. Please enter only '0's and '1's.\n");
        return 1;
    }

    for (int i = 0; i < strlen(data); i++) {
        if (data[i] == '1') {
            onesCount++;
        }
    }

    printf("\nResults for data stream: %s\n", data);
    printf("Number of 1s detected: %d\n\n", onesCount);
    printf("--------------------------------------------\n\n");

    char evenParityBit = (onesCount % 2 == 0) ? '0' : '1';
    char oddParityBit = (onesCount % 2 != 0) ? '0' : '1';

    printf("EVEN PARITY:\n");
    printf("    Parity Bit: %c\n", evenParityBit);
    printf("    Transmitted Data: %s%c\n\n", data, evenParityBit);

    printf("ODD PARITY:\n");
    printf("    Parity Bit: %c\n", oddParityBit);
    printf("    Transmitted Data: %s%c\n\n", data, oddParityBit);

    return 0;
}