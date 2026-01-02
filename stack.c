#include "stack.h" //stack header


/*
Purpose: This function will initialize the stack

@param pStack : LinkedStack *pStack - a pointer to the stack structure

Returns: void
*/
void initializeLinkedStack(singlyLinkedStack *pStack)
{   
    //Stack is empty
    pStack->pTop = NULL;
}


/*
Purpose: This function will check if the stack is empty

@param pStack : LinkedStack *pStack - a pointer to the stack structure

Returns: 1 - empty, 0 - not empty
*/
int emptyLinkedStack(singlyLinkedStack *pStack)
{   
    //Return 1 if stack is empty
    return pStack->pTop == NULL;
}


/*
Purpose: Pushes a new node with the give name to the top of the stack

@param pStack : LinkedStack *pStack - a pointer to the stack structure
@param name : const char* name - the name to be stored in the new stack node

Returns: void
*/
void pushLinkedStack(singlyLinkedStack *pStack, const char* name)
{
    //Allocate memory for the new node
    singlyStackNode *pNew = (singlyStackNode *)malloc(sizeof(singlyStackNode));

    //Copy the name to the new node
    strcpy(pNew->nName, name);

    //Point the new node to the current top
    pNew->pNext = pStack->pTop;

    //Set the new node as the top
    pStack->pTop = pNew;
}


/*
Purpose: This function will removes and returns the name taht's stored at the top of the stack

@param pStack : LinkedStack *pStack - a pointer to the stack structure

Returns: the name to be stored in the removed node, or NULL if stack is empty
*/
char* popLinkedStack(singlyLinkedStack *pStack)
{
    char *nResult;

    //If empty, return NULL
    if(emptyLinkedStack(pStack)){
        return NULL;
    }

    //Hold the top node temporarily
    singlyStackNode *pTemp = pStack->pTop;

    //Move pointer to next node
    pStack->pTop = pTemp->pNext;

    //Allocate memory to tore the popped name
    nResult = (char *)malloc(sizeof(char) * MAX_CHAR);
    if (nResult != NULL) {
        strcpy(nResult, pTemp->nName);
    }

    //Free the popped node
    free(pTemp);

    return nResult;
}


/*
Purpose: This function will return the name that is placed at the top of the stack without remove it

@param pStack : LinkedStack *pStack - a pointer to the stack structure

Returns: the name at the top of the stack, or NULL if empty
*/
char* peekLinkedStack(singlyLinkedStack *pStack)
{
    //If empty, return NULL
    if(emptyLinkedStack(pStack)){
        return NULL;
    }

    //Return the name at the top
    return pStack->pTop->nName;
}


/*
Purpose: This function will clear all the nodes from the stack and free memory

@param pStack : LinkedStack *pStack - a pointer to the stack structure

Returns: void
*/
void clearLinkedStack(singlyLinkedStack *pStack)
{
    //Pop and free nodes until stack is empty
    while(!emptyLinkedStack(pStack))
    {
        singlyStackNode *pTemp = pStack->pTop;
        pStack->pTop = pTemp->pNext;
        free(pTemp);
    }
}