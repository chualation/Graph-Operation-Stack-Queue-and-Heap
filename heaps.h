#ifndef HEAPS_H
#define HEAPS_H

#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAX_HEAP 100
#define MAX_CHAR 257

/*
Purpose: Represents a node in the heap

@ nName   : character array to store the name or identifier
@ nWeight : integer weight associated with the node
*/
typedef struct{
    char nName[MAX_CHAR];
    int nWeight;
}HeapNode;


/*
Purpose: Represents a min-heap data structure

@ nData : array of HeapNode elements
@ nSize : current number of elements in the heap
*/
typedef struct{
    HeapNode nData[MAX_HEAP];
    int nSize;
}Heap;

//Function Prototypes
void initializeHeap(Heap *pHeap);
int isEmptyHeap(Heap *pHeap);
void swapHeapNodes(HeapNode *pFirst, HeapNode *pSecond);
int getHeapIndex(Heap *pHeap, const char *pName);
void heapUp(Heap *pHeap, int nIndex);
void heapDown(Heap *pHeap, int nIndex);
void insertHeap(Heap *pHeap, const char *pName, int nWeight);
HeapNode extractHeap(Heap *pHeap);
void lowerCost(Heap *pHeap, const char *pName, int nNewCost);
int contains(Heap *pHeap, const char *pName);

#endif
