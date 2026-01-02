#include "queue.h" //queue header


/*
Purpose: This function nitializes the queue 

@param pQueue : singlyLinkedQueue *pQueue - a pointer to the queue structure

Returns: void
*/
void initializeLinkedQueue(singlyLinkedQueue *pQueue)
{
    //Set the front of the queue to NULL
    pQueue->pHead = NULL;

    //Set the end of the queue to NULL
    pQueue->pTail = NULL;
}


/*
Purpose: This function will check if the queue is empt

@param pQueue : singlyLinkedQueue *pQueue - a pointer to the queue structure

Returns: 1 - empty, 0 - not empty
*/
int isEmptyLinkedQueue(singlyLinkedQueue *pQueue)
{
    //Empty if head is NULL
    return pQueue->pHead == NULL;
}


/*
Purpose: This function will add a new node with the given name to the end (tail) of the queue

@param pQueue : singlyLinkedQueue *pQueue - a pointer to the queue structure
@param name   : const char* name - the name to store in the new queue node

Returns: void
*/
void enqueueLinkedQueue(singlyLinkedQueue *pQueue, const char* name)
{
    //Allocate memory for the new node
    singlyQueueNode *pNew = (singlyQueueNode *)malloc(sizeof(singlyQueueNode));
    strcpy(pNew->nName, name);
    pNew->pNext = NULL;

    //If the queue is empty, the new node becomes both the head and tail
    if(isEmptyLinkedQueue(pQueue)){
        pQueue->pHead = pQueue->pTail = pNew;
    //Else, attach to the tail and update the tail
    }else{
        pQueue->pTail->pNext = pNew;
        pQueue->pTail = pNew;
    }
}


/*
Purpose: This function will remove and return the name stored at the front (head) of the queue

@param pQueue : singlyLinkedQueue *pQueue - a pointer to the queue structure

Returns: the name stored in the removed node or NULL if empty
*/
char* dequeueLinkedQueue(singlyLinkedQueue *pQueue)
{
    char *nResult;

    //If empty, nothing to dequeue
    if(isEmptyLinkedQueue(pQueue)){ 
        return NULL;
    }

    //Hold the node to remove temporarily
    singlyQueueNode *pTemp = pQueue->pHead;
    pQueue->pHead = pTemp->pNext;

    //If queue is empty, update the tal
    if(pQueue->pHead == NULL){
        pQueue->pTail = NULL;
    }

    //Allocate the memory for the string
    nResult = (char *)malloc(sizeof(char) * MAX_CHAR);
    if(nResult != NULL){
        strcpy(nResult, pTemp->nName);
    }

    //Free the dequeued node
    free(pTemp);

    return nResult;
}


/*
Purpose: This function will return the name stored at the front (head) of the queue without removing it

@param pQueue : singlyLinkedQueue *pQueue - a pointer to the queue structure

Returns: the name at the front of the queue or NULL if empty
*/
char *peekLinkedQueue(singlyLinkedQueue *pQueue)
{
    //If empty, return NULL
    if(isEmptyLinkedQueue(pQueue)){
        return NULL;
    }

    //Return the name at the head
    return pQueue->pHead->nName;
}


/*
Purpose: This function will clear all the nodes from the stack and free memory

@param pQueue : singlyLinkedQueue *pQueue - a pointer to the queue structure

Returns: void
*/
void clearLinkedQueue(singlyLinkedQueue *pQueue)
{   
    //Keep removing nodes until the queue is empty
    while(!isEmptyLinkedQueue(pQueue)){
        singlyQueueNode *pTemp = pQueue->pHead;
        pQueue->pHead = pTemp->pNext;
        free(pTemp);
    }

    //Make sure the tail is also reset
    pQueue->pTail = NULL;
}