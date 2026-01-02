#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 257

/*
Purpose: Represents a node in a singly linked stack

@ nName : to store node
@ pNext: a pointer to the next node
*/
typedef struct singlyStackNode{
    char nName[MAX_CHAR];
    struct singlyStackNode *pNext;
}singlyStackNode;


/*
Purpose: Represents the stack itself using singly linked list

@ pTop: a pointer to the top node of the stack
*/
typedef struct{
    singlyStackNode *pTop;
}singlyLinkedStack;

//Function Prototypes
void initializeLinkedStack(singlyLinkedStack *pStack);
int emptyLinkedStack(singlyLinkedStack *pStack);
void pushLinkedStack(singlyLinkedStack *pStack, const char* name);
char* popLinkedStack(singlyLinkedStack *pStack);
char* peekLinkedStack(singlyLinkedStack *pStack);
void clearLinkedStack(singlyLinkedStack *pStack);

#endif