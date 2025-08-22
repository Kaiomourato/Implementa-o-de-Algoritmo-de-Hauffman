#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

// Verifica se nó é folha
int isLeaf(Node* root) {
    return !(root->left) && !(root->right);
}

// Cria a MinHeap inicial
MinHeap* createAndBuildMinHeap(char data[], int freq[], int size) {
    MinHeap* minHeap = createMinHeap(size);
    for (int i = 0; i < size; ++i)
        minHeap->array[i] = createNode(data[i], freq[i]);
    minHeap->size = size;
    buildMinHeap(minHeap);
    return minHeap;
}

// Constrói a árvore de Huffman
Node* buildHuffmanTree(char data[], int freq[], int size) {
    Node *left, *right, *top;
    MinHeap* minHeap = createAndBuildMinHeap(data, freq, size);

    while (!isSizeOne(minHeap)) {
        left = extractMin(minHeap);
        right = extractMin(minHeap);

        top = createNode('$', left->freq + right->freq);
        top->left = left;
        top->right = right;

        insertMinHeap(minHeap, top);
    }
    return extractMin(minHeap);
}

// Geração dos códigos
void storeCodes(Node* root, int arr[], int top, char codes[256][256]) {
    if (root->left) {
        arr[top] = 0;
        storeCodes(root->left, arr, top + 1, codes);
    }
    if (root->right) {
        arr[top] = 1;
        storeCodes(root->right, arr, top + 1, codes);
    }
    if (isLeaf(root)) {
        codes[(unsigned char)root->data][0] = '\0';
        for (int i = 0; i < top; i++) {
            sprintf(codes[(unsigned char)root->data] + strlen(codes[(unsigned char)root->data]), "%d", arr[i]);
        }
    }
}

// Codificação da string
char* encodeString(char* str, char codes[256][256]) {
    char* encoded = (char*) malloc(1024 * sizeof(char));
    encoded[0] = '\0';
    for (int i = 0; str[i] != '\0'; i++) {
        strcat(encoded, codes[(unsigned char)str[i]]);
    }
    return encoded;
}
