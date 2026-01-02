#include "MST.h" //MST header


/*
Purpose: This function will find the index of the vertex with the smallest weight that has not been checked

@param nChecked : int - array that indicates whether each vertex has been included in the MST
@param nWeight : int - array of edge weights to each vertex
@param nName : char - array of vertex names
@param nCount : int - number of vertices in the graph

Returns: index of the vertex with the minimum weight 
*/
int getMinVertex(int nChecked[], int nWeight[], char nName[][MAX_CHAR], int nCount)
{
    //Initliaze index to invalid value
    int nIndex = -1;

    for(int i = 0; i < nCount; i++){
        // Only conider unchecked vertice
        if(!nChecked[i]){
            // If first vertex i uncheck or ha a maller weight, or has the same weight but is smaller (name-wise), update to the current vertex index
            if(nIndex == -1 || nWeight[i] < nWeight[nIndex] || (nWeight[i] == nWeight[nIndex] && strcmp(nName[i], nName[nIndex]) < 0)) {
                nIndex = i;
            }
        }
    }
    return nIndex;
}


/*
Purpose: This function will generate and print the Minimum Spanning Tree (MST) of the graph using Prim’s algorithm

@param pGraph : adjacencyGraph* - pointer to the graph structure

Returns: void
*/
void printMST(adjacencyGraph *pGraph)
{
    adjacencyVertexNode *pVertex;           //pointer to a vertex in the graph  
    adjacencyEdgeNode *pEdge;               //pointer to an edge in the vertex
    MSTEdge nEdges[MAX_MST];                //store the final MST edge
    MSTEdge nSwapTemp;                      //for swapping

    char nNames[MAX_MST][MAX_CHAR];         //stores the vertex names
    int nWeight[MAX_MST];                   //stores the minimum weight 
    char nParent[MAX_MST][MAX_CHAR];        //stores the parent
    int nChecked[MAX_MST] = {0};            //flag
    char nSorted[MAX_MST][MAX_CHAR];        //store the sorted vertice
    char nTemp[MAX_CHAR];                   //a temp array

    int nCount = 0;         //total number of vertice
    int nCurrIndex;         //index of vurrent vertex
    int nChildIndex;        //index of children vertex
    int nEdgeCount = 0;     //counter for the number of edges included in MST
    int nTotalWeight = 0;   //stores the total weight of MST

    Heap nHeap;     //heap for prim's algorithm
    HeapNode nMin;  //stores the minimum node

    // Collect all vertex name from the graph
    for(pVertex = pGraph->pHead; pVertex != NULL; pVertex = pVertex->pNext){
        strcpy(nNames[nCount++], pVertex->nName);
    }

    // Initialize 
    for(int i = 0; i < nCount; i++){
        nWeight[i] = INT_MAX;
        nParent[i][0] = '\0';
    }

    // Start from the first vertex
    nWeight[0] = 0; 
    initializeHeap(&nHeap);
    insertHeap(&nHeap, nNames[0], 0);

    // While not empty, loop
    while(!isEmptyHeap(&nHeap)){ 
        nMin = extractHeap(&nHeap);

        // Find the index of the extracted vertex
        for(nCurrIndex = 0; nCurrIndex < nCount; nCurrIndex++){
            if(strcmp(nMin.nName, nNames[nCurrIndex]) == 0){
                break;
            }
        }

        // Skip if already added to MST
        if(nChecked[nCurrIndex]){
            continue;
        }
        nChecked[nCurrIndex] = 1;

        // Get the current vertex
        pVertex = findVertex(pGraph, nNames[nCurrIndex]);

        //Travere through the children
        for(pEdge = pVertex->pEdgeList; pEdge != NULL; pEdge = pEdge->pNext){
            for(nChildIndex = 0; nChildIndex < nCount; nChildIndex++){
                if(strcmp(nNames[nChildIndex], pEdge->nDest) == 0 && !nChecked[nChildIndex]){

                    //If a smaller weight or equal weight is found, update the weight and parent
                    if(pEdge->nWeight < nWeight[nChildIndex] || (pEdge->nWeight == nWeight[nChildIndex] && strcmp(nNames[nCurrIndex], nParent[nChildIndex]) < 0)){
                        nWeight[nChildIndex] = pEdge->nWeight;
                        strcpy(nParent[nChildIndex], nNames[nCurrIndex]);

                        // Update or inet into the heap
                        if(contains(&nHeap, nNames[nChildIndex])){
                            lowerCost(&nHeap, nNames[nChildIndex], nWeight[nChildIndex]);
                        }else{
                            insertHeap(&nHeap, nNames[nChildIndex], nWeight[nChildIndex]);
                        }
                    }
                }
            }
        }
    }
    
    // Print the header
    printf("MST(G) = (V,E)\n");

    // Sort and print the vertices
    for(int i = 0; i < nCount; i++){
        strcpy(nSorted[i], nNames[i]);
    }

    // Sort the vertex name in lexicographic order
    for(int i = 0; i < nCount - 1; i++){
        for(int j = i + 1; j < nCount; j++){
            if(strcmp(nSorted[i], nSorted[j]) > 0){
                strcpy(nTemp, nSorted[i]);
                strcpy(nSorted[i], nSorted[j]);
                strcpy(nSorted[j], nTemp);
            }
        }
    }

    // Print the sorted vertex list
    printf("V = {");
    for(int i = 0; i < nCount; i++){
        if(i > 0){
            printf(", ");
        }
        printf("%s", nSorted[i]);
    }
    printf("}\n");

    // Collect MST edges
    for(int i = 0; i < nCount; i++){
        if(nParent[i][0] != '\0'){
            // Always print (smaller, larger)
            if(strcmp(nParent[i], nNames[i]) < 0){
                strcpy(nEdges[nEdgeCount].nFirstVertex, nParent[i]);
                strcpy(nEdges[nEdgeCount].nSecondVertex, nNames[i]);
            }else{
                strcpy(nEdges[nEdgeCount].nFirstVertex, nNames[i]);
                strcpy(nEdges[nEdgeCount].nSecondVertex, nParent[i]);
            }
            nEdges[nEdgeCount].nWeight = nWeight[i];
            nTotalWeight += nWeight[i];
            nEdgeCount++;
        }
    }

    // Sort edges lexicographically
    for(int i = 0; i < nEdgeCount - 1; i++){
        for(int j = i + 1; j < nEdgeCount; j++){
            if(strcmp(nEdges[i].nFirstVertex, nEdges[j].nFirstVertex) > 0 || (strcmp(nEdges[i].nFirstVertex, nEdges[j].nFirstVertex) == 0 && strcmp(nEdges[i].nSecondVertex, nEdges[j].nSecondVertex) > 0) || (strcmp(nEdges[i].nFirstVertex, nEdges[j].nFirstVertex) == 0 && strcmp(nEdges[i].nSecondVertex, nEdges[j].nSecondVertex) == 0 && nEdges[i].nWeight > nEdges[j].nWeight)){
                nSwapTemp = nEdges[i];
                nEdges[i] = nEdges[j];
                nEdges[j] = nSwapTemp;
            }
        }
    }

    // Print the sorted list 
    printf("E = {\n");
    for(int i = 0; i < nEdgeCount; i++){
        printf("    (%s, %s, %d)", nEdges[i].nFirstVertex, nEdges[i].nSecondVertex, nEdges[i].nWeight);
        if(i < nEdgeCount - 1){
            printf(",\n");
        }
    }

    if(nEdgeCount == 0){
        printf("\n");
    }
    printf("\n}\n");

    // Print total weight
    printf("Total Edge Weight: %d\n", nTotalWeight);
} 
