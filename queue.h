#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 257

/*
Purpose: Represents a node in a singly linked queue

@ nName : character array to store the name
@ pNext : pointer to the next node in the queue
*/
typedef struct singlyQueueNode {
    char nName[MAX_CHAR];
    struct singlyQueueNode *pNext;
}singlyQueueNode;


/*
Purpose: Represents a queue using a singly linked list

@ pHead : pointer to the front (head) node of the queue
@ pTail : pointer to the rear (tail) node of the queue
*/
typedef struct {
    singlyQueueNode *pHead;
    singlyQueueNode *pTail;
}singlyLinkedQueue;

// Function Prototypes
void initializeLinkedQueue(singlyLinkedQueue *pQueue);
int isEmptyLinkedQueue(singlyLinkedQueue *pQueue);
void enqueueLinkedQueue(singlyLinkedQueue *pQueue, const char* name);
char* dequeueLinkedQueue(singlyLinkedQueue *pQueue);
char* peekLinkedQueue(singlyLinkedQueue *pQueue);
void clearLinkedQueue(singlyLinkedQueue *pQueue);

#endif