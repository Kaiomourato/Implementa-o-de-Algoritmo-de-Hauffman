#include <string.h>
#include "frequency.h"

// Conta as frequências dos caracteres
void calculateFrequencies(char* str, char* uniqueChars, int* freqs, int* size) {
    int freq[256] = {0};

    for (int i = 0; str[i] != '\0'; i++)
        freq[(unsigned char)str[i]]++;

    *size = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i]) {
            uniqueChars[*size] = (char) i;
            freqs[*size] = freq[i];
            (*size)++;
        }
    }
}
