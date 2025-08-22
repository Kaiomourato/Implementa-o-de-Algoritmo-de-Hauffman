#ifndef MINHEAP_H
#define MINHEAP_H

typedef struct Node {
    char data;
    unsigned freq;
    struct Node *left, *right;
} Node;

typedef struct MinHeap {
    unsigned size;
    unsigned capacity;
    Node** array;
} MinHeap;

// Funções da MinHeap
Node* createNode(char data, unsigned freq);
MinHeap* createMinHeap(unsigned capacity);
void swapNode(Node** a, Node** b);
void minHeapify(MinHeap* minHeap, int idx);
int isSizeOne(MinHeap* minHeap);
Node* extractMin(MinHeap* minHeap);
void insertMinHeap(MinHeap* minHeap, Node* node);
void buildMinHeap(MinHeap* minHeap);

#endif
