#ifndef HUFFMAN_H
#define HUFFMAN_H

#include "minheap.h"

// Funções principais
Node* buildHuffmanTree(char data[], int freq[], int size);
void storeCodes(Node* root, int arr[], int top, char codes[256][256]);
char* encodeString(char* str, char codes[256][256]);

#endif
