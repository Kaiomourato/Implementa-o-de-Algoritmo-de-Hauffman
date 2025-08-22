#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"
#include "frequency.h"

int main() {
    char str[1024];
    printf("Digite a string a ser comprimida: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    char uniqueChars[256];
    int freqs[256];
    int size;

    // 1. Frequências
    calculateFrequencies(str, uniqueChars, freqs, &size);

    // 2. Árvore de Huffman
    Node* root = buildHuffmanTree(uniqueChars, freqs, size);

    // 3. Códigos
    char codes[256][256];
    for (int i = 0; i < 256; i++) codes[i][0] = '\0';

    int arr[256], top = 0;
    storeCodes(root, arr, top, codes);

    // 4. Exibir códigos
    printf("\nCodigos de Huffman:\n");
    for (int i = 0; i < size; i++)
        printf("%c: %s\n", uniqueChars[i], codes[(unsigned char)uniqueChars[i]]);

    // 5. Codificação
    char* encodedStr = encodeString(str, codes);
    printf("\nString comprimida (bits): %s\n", encodedStr);

    free(encodedStr);
    return 0;
}
