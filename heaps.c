#include "heaps.h" // heaps header

/*
Purpose: this function will initialize the heap 

@param pHeap : Heap* - pointer to the heap structure

Returns: void
*/
void initializeHeap(Heap *pHeap)
{
    //Initialize to empty heap
    pHeap->nSize = 0;
}

/*
Purpose: This function will check if the heap is empty

@param pHeap : Heap* - pointer to the heap structure

Returns: 1 - empty, 0 - not empty
*/
int isEmptyHeap(Heap *pHeap)
{
    //If heap is not empty, return 0
    return pHeap->nSize == 0;
}

/*
Purpose: This function will swap the contents of the 2 heap nodes

@param pFirst  : HeapNode* - pointer to the first heap node
@param pSecond : HeapNode* - pointer to the second heap node

Returns: void
*/
void swapHeapNodes(HeapNode *pFirst, HeapNode *pSecond)
{
    HeapNode nTemp;

    //Swap the nodes
    nTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = nTemp;
}

/*
Purpose: This function will find the index of a node in the heap based on its name

@param pHeap : Heap* - pointer to the heap structure
@param pName : const char* - the name to search for

Returns: index - found, -1 - not found
*/
int getHeapIndex(Heap *pHeap, const char *pName) 
{
    int nIndex;

    //Use linear search to find the index in the heap array
    for(nIndex = 0; nIndex < pHeap->nSize; nIndex++){
        if(strcmp(pHeap->nData[nIndex].nName, pName) == 0){
            return nIndex;
        }
    }

    return -1;
}

/*
Purpose: This function moves a node up the heap 

@param pHeap  : Heap* - pointer to the heap structure
@param nIndex : int - index of the node to move up

Returns: void
*/
void heapUp(Heap *pHeap, int nIndex)
{
    int nParent;

    while(nIndex > 0){
        // Get parent index
        nParent = (nIndex-1) / 2;

        //If child < parent, swap
        if(pHeap->nData[nIndex].nWeight < pHeap->nData[nParent].nWeight){
            swapHeapNodes(&pHeap->nData[nIndex], &pHeap->nData[nParent]);
            //Move up
            nIndex = nParent;
        }else{
            break;
        }
    }
}

/*
Purpose: This function moves a node down the heap 

@param pHeap  : Heap* - pointer to the heap structure
@param nIndex : int - index of the node to move down

Returns: void
*/
void heapDown(Heap *pHeap, int nIndex)
{
    int nMin, nLeft, nRight;
    nMin = nIndex;

    while(1){
        //Calculate child 
        nLeft = 2 * nIndex + 1;
        nRight = 2 * nIndex + 2;

        //Check if left child is smaller
        if(nLeft < pHeap->nSize && pHeap->nData[nLeft].nWeight < pHeap->nData[nMin].nWeight){
            nMin = nLeft;
        }

        //Check if right child is smaller
        if(nRight < pHeap->nSize && pHeap->nData[nRight].nWeight < pHeap->nData[nMin].nWeight){
            nMin = nRight;
        }

        //If either child is smaller, swap
        if(nMin != nIndex){
            swapHeapNodes(&pHeap->nData[nIndex], &pHeap->nData[nMin]);
            nIndex = nMin;
        }else{
            break;
        }
    }
}

/*
Purpose: This function inserts a new node into the heap 

@param pHeap   : Heap* - pointer to the heap structure
@param pName   : const char* - name of the new node
@param nWeight : int - weight (priority) of the new node

Returns: void
*/
void insertHeap(Heap *pHeap, const char *pName, int nWeight)
{
    int nIndex = pHeap->nSize++;

    //Copy weight and name to the new node
    strcpy(pHeap->nData[nIndex].nName, pName);
    pHeap->nData[nIndex].nWeight = nWeight;

    //Restore heap order
    heapUp(pHeap, nIndex);
}

/*
Purpose: This function removes and returns the node with the smallest weight from the heap

@param pHeap : Heap* - pointer to the heap structure

Returns: nMin 
*/
HeapNode extractHeap(Heap *pHeap)
{
    HeapNode nMin = pHeap->nData[0];

    //Replace with the last node
    pHeap->nData[0] = pHeap->nData[--pHeap->nSize];

    //Restpre heap structure
    heapDown(pHeap, 0);

    return nMin;
}

/*
Purpose: This function ;owers the weight (cost) of an existing node

@param pHeap    : Heap* - pointer to the heap structure
@param pName    : const char* - name of the node to update
@param nNewCost : int - new lower weight for the node

Returns: void
*/
void lowerCost(Heap *pHeap, const char *pName, int nNewCost)
{
    int nIndex = getHeapIndex(pHeap, pName);

    //Only update if the node exist and weight is lower
    if(nIndex != -1 && nNewCost < pHeap->nData[nIndex].nWeight){
        pHeap->nData[nIndex].nWeight = nNewCost;
        //Restore heap order
        heapUp(pHeap, nIndex);
    }
}

/*
Purpose: This function checks if a node with the given name exists in the heap

@param pHeap : Heap* - pointer to the heap structure
@param pName : const char* - name to search for

Returns: 1 - found, 0 - not found
*/
int contains(Heap *pHeap, const char *pName)
{
    return getHeapIndex(pHeap, pName) != -1;
}
