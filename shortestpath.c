#include "shortestpath.h"


/*
Purpose: This function finds and prints the shortest path using Dijkstra’s algorithm

@param pGraph : adjacencyGraph* - pointer to the graph structure
@param pStart : const char* - starting vertex name
@param pEnd   : const char* - destination vertex name

Returns: void
*/
void printShortestPath(adjacencyGraph *pGraph, const char *pStart, const char *pEnd)
{
    adjacencyVertexNode *pVertex;               //vertex pointer
    adjacencyEdgeNode *pEdge;                   //edge pointer

    char nNames[MAX_DIJK_PATH][MAX_CHAR];       //all vertex name
    int nCost[MAX_DIJK_PATH];                   //cosst from start to each vertex
    char nParent[MAX_DIJK_PATH][MAX_CHAR];      //parent of each vertex 
    int nChecked[MAX_DIJK_PATH] = {0};          //to check if the vertex is already procesed

    int nCount = 0;         //total number of vertice in the graph
    int nCurrIndex;         //stores index of current vertex
    int nChildIndex;        //stores index of child vertex
    int nStartIndex = -1;   //stores the ibdex if startex vertex 
    int nEndIndex = -1;     //stores the index of the destination vertex
    int nNewCost;           //temp variable to calculate the new path
    int nPathLength = 0;    //stores path length
    int nTraceIndex;        //to recontruct the path

    char nPath[MAX_DIJK_PATH][MAX_CHAR];   //stores the final shortet path in revere

    Heap nHeap;     // to elect the next vertex with the lowest cot
    HeapNode nMin;  //temp variable to hold the minimum cost vertex

    // Collect all vertex name from the graph
    for(pVertex = pGraph->pHead; pVertex != NULL; pVertex = pVertex->pNext){
        strcpy(nNames[nCount++], pVertex->nName);
    }

    // Initialize cost and parent arrays
    for(int i = 0; i < nCount; i++){
        nCost[i] = INT_MAX;
        nParent[i][0] = '\0';
        if(strcmp(nNames[i], pStart) == 0){
            nStartIndex = i;
        }

        if(strcmp(nNames[i], pEnd) == 0){
            nEndIndex = i;
        }
    }

    // Exit if either vertex i not found
    if(nStartIndex == -1 || nEndIndex == -1){
        printf("\n");
        return;
    }

    // Dijktra's algortihm
    initializeHeap(&nHeap);
    nCost[nStartIndex] = 0;
    insertHeap(&nHeap, nNames[nStartIndex], 0);

    // While not empty, loop
    while(!isEmptyHeap(&nHeap)){
        nMin = extractHeap(&nHeap);

        // Find the index of the vertices
        for(nCurrIndex = 0; nCurrIndex < nCount; nCurrIndex++){
            if(strcmp(nMin.nName, nNames[nCurrIndex]) == 0){
                break;
            }
        }

        // Skip if proceed
        if(nChecked[nCurrIndex]){
            continue;
        }
        nChecked[nCurrIndex] = 1;

        // Get the current vertex's pointer
        pVertex = findVertex(pGraph, nNames[nCurrIndex]);

        // Traverse all edges from the current vertex
        for(pEdge = pVertex->pEdgeList; pEdge != NULL; pEdge = pEdge->pNext){
            for(nChildIndex = 0; nChildIndex < nCount; nChildIndex++){

                //If the edge lead to an unchecked child, compute the new cost
                if(strcmp(pEdge->nDest, nNames[nChildIndex]) == 0 && !nChecked[nChildIndex]){
                    nNewCost = nCost[nCurrIndex] + pEdge->nWeight;

                    // Update the new path if cheaper, same cost but smaller parent
                    if(nNewCost < nCost[nChildIndex] || (nNewCost == nCost[nChildIndex] && strcmp(nNames[nCurrIndex], nParent[nChildIndex]) < 0)){
                        nCost[nChildIndex] = nNewCost;
                        strcpy(nParent[nChildIndex], nNames[nCurrIndex]);
                        
                        // Update the heap 
                        if(contains(&nHeap, nNames[nChildIndex])){
                            lowerCost(&nHeap, nNames[nChildIndex], nNewCost);
                        }else{
                            insertHeap(&nHeap, nNames[nChildIndex], nNewCost);
                        }
                    }
                }
            }
        }
    }

    // If no path found, exit
    if(nCost[nEndIndex] == INT_MAX){
        return;
    }

    // Trace the path from destination
    nTraceIndex = nEndIndex;
    while(1){
        
        // Add the current vertex name
        strcpy(nPath[nPathLength++], nNames[nTraceIndex]);

        // If starting vertex is reached, stop tracing
        if(strcmp(nNames[nTraceIndex], pStart) == 0){
            break;
        }

        // Find the i ndex of the parent of the current vertex
        for(int i = 0; i < nCount; i++){
            if(strcmp(nNames[i], nParent[nTraceIndex]) == 0){
                nTraceIndex = i;
                break;
            }
        }
    }

    // Print the reconstructed path 
    for(int i = nPathLength - 1; i >= 0; i--){
        printf("%s", nPath[i]);
        if(i != 0){
            printf(" -> ");
        }
    }
    // Print the total cot of the shortest path
    printf("; Total edge cost = %d\n", nCost[nEndIndex]);
}
