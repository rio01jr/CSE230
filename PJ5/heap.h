#ifndef HEAP_H
#define HEAP_H
#include "data_structures.h"


void printHeap(HEAP *pHeap);
void buildHeap(HEAP *pHeap, ELEMENT **V);
void minHeapify(HEAP *pHeap, int i);
pELEMENT extractMin(HEAP *pHeap);
void shiftUp(HEAP *pHeap, ELEMENT **V, int i);
void insert(HEAP *heap, ELEMENT *i);
void decreaseKey(HEAP *heap, int pos, double newKey);

#endif