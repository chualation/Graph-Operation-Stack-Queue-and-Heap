#include "graph.h" // graph header

/*
Purpose: This function initializes the graph 

@param pGraph : adjacencyGraph* - pointer to the graph structure

Returns: void
*/
void initializeGraph(adjacencyGraph *pGraph)
{
    //Initialize the graph
    pGraph->pHead = 0;
}

/*
Purpose: This function finds and returns a pointer to the vertex with the specified name

@param pGraph : adjacencyGraph* - pointer to the graph structure
@param pName  : const char* - name of the vertex to find

Returns:  pointer to the found vertex or NULL if not found
*/
adjacencyVertexNode* findVertex(adjacencyGraph *pGraph, const char *pName)
{
    // Start from the head of theh list 
    adjacencyVertexNode *pCurr = pGraph->pHead;

    //Traverse the linked list
    while(pCurr != NULL){
        if(strcmp(pCurr->nName, pName) == 0){
            return pCurr;
        }
        pCurr = pCurr->pNext;
    }

    return NULL;
}

/*
Purpose: This function adds a new vertex to the graph if it doesn't already exist

@param pGraph : adjacencyGraph* - pointer to the graph structure
@param pName  : const char* - name of the new vertex

Returns: 1 - added, 0 - already exists
*/
int addVertex(adjacencyGraph *pGraph, const char *pName)
{
    adjacencyVertexNode *newVertex;
    adjacencyVertexNode *pCurr;

    //Remove duplicates
    if(findVertex(pGraph, pName) != NULL){
        return 0;
    }

    //Allocate memory for the new vertex
    newVertex = (adjacencyVertexNode *)malloc(sizeof(adjacencyVertexNode));
    if(!newVertex){
        return 0;
    }

    //Set the vertex data
    strcpy(newVertex->nName, pName);
    newVertex->pEdgeList = NULL;
    newVertex->pNext = NULL;

    //Insert at the  end of the vertex list
    if(pGraph->pHead == NULL){
        //If list i empty, new vertex becomes the head
        pGraph->pHead = newVertex;
    }else{
        //Otherwise, traverse to the end
        pCurr = pGraph->pHead;
        while(pCurr->pNext != NULL){
            pCurr = pCurr->pNext;
        }
        //Link the new vertex to the end
        pCurr->pNext = newVertex;
    }
    return 1;
}

/*
Purpose: This function Adds an undirected edge between two existing vertices

@param pGraph  : adjacencyGraph* - pointer to the graph structure
@param pStart  : const char* - starting vertex
@param pEnd    : const char* - ending vertex
@param nWeight : int - weight of the edge

Returns:1 - added, 0 - not found or already exists
*/
int addEdge(adjacencyGraph *pGraph, const char *pStart, const char *pEnd, int nWeight)
{
    adjacencyVertexNode *pStartVertex = findVertex(pGraph, pStart);
    adjacencyVertexNode *pEndVertex = findVertex(pGraph, pEnd);
    adjacencyEdgeNode *pEdgeNode;
    adjacencyEdgeNode *pNewEdge;
    adjacencyEdgeNode *pNewEdgeBack;

    //Both vertices must exist
    if(!pStartVertex || !pEndVertex){
        return 0;
    }

    //Check if the edge exists
    pEdgeNode = pStartVertex->pEdgeList;
    while(pEdgeNode != NULL){
        if(strcmp(pEdgeNode->nDest, pEnd) == 0){
            return 0;
        }
        pEdgeNode = pEdgeNode->pNext;
    }

    //Create a new edge from pStart and pEnd
    pNewEdge = (adjacencyEdgeNode *)malloc(sizeof(adjacencyEdgeNode));
    if(!pNewEdge){
        //Allocation failed
        return 0;
    }
    strcpy(pNewEdge->nDest, pEnd);              //Set destination vertex name
    pNewEdge->nWeight = nWeight;                //Set edge weight
    pNewEdge->pNext = pStartVertex->pEdgeList;  //Inset to the front of the edge list
    pStartVertex->pEdgeList = pNewEdge;         //Update edge list

    //Create a reverse edge from pEnd to pStart
    pNewEdgeBack = (adjacencyEdgeNode *)malloc(sizeof(adjacencyEdgeNode));
    if(!pNewEdgeBack){
        //Allocation failed
        return 0;
    }
    strcpy(pNewEdgeBack->nDest, pStart);            //Set destination to the original start
    pNewEdgeBack->nWeight = nWeight;                //Set the same weight
    pNewEdgeBack->pNext = pEndVertex->pEdgeList;    //Insert at the front of pEnd's edge list
    pEndVertex->pEdgeList = pNewEdgeBack;           //Update edge list

    return 1;
}


/*
Purpose: This function checks if an edge exists between two vertices

@param pGraph : adjacencyGraph* - pointer to the graph structure
@param pStart : const char* - starting vertex
@param pEnd   : const char* - destination vertex

Returns: 1 - exists, 0 - does not exists
*/
int edgeExists(adjacencyGraph *pGraph, const char *pStart, const char *pEnd)
{
    //Find the starting vertex in the graph
    adjacencyVertexNode *pStartVertex = findVertex(pGraph, pStart);
    if(!pStartVertex){
        return 0;
    }

    //traverse the edge list of the start vertex
    adjacencyEdgeNode *pEdgeNode = pStartVertex->pEdgeList;
    while(pEdgeNode != NULL){
        //if destination matches pEnd, edge exists
        if(strcmp(pEdgeNode->nDest, pEnd) == 0){
            return 1;
        }
        //Move to next edge
        pEdgeNode = pEdgeNode->pNext;
    }
    return 0;
}


/*
Purpose: This function returns the degree of a given vertex 

@param pGraph : adjacencyGraph* - pointer to the graph structure
@param pName  : const char* - name of the vertex

Returns: int - number of edges, -1 - not found
*/
int getDegree(adjacencyGraph *pGraph, const char *pName)
{
    int nCount;

    //Find the vertex in the graph
    adjacencyVertexNode *pVertex = findVertex(pGraph, pName);
    if(!pVertex){
        return -1;
    }

    //Count how many edges there are in the adjacency list
    nCount = 0;
    adjacencyEdgeNode *pEdgeNode = pVertex->pEdgeList;
    while(pEdgeNode != NULL){
        nCount++;                       //Increment for each edge
        pEdgeNode = pEdgeNode->pNext;   //Move to next edge
    }

    return nCount;
}


/*
Purpose: This function prints the entire graph in set notation for vertices and edges

@param pGraph : adjacencyGraph* - pointer to the graph structure

Returns: void
*/
void printGraph(adjacencyGraph *pGraph)
{
    adjacencyVertexNode *pVertex;
    adjacencyEdgeNode *pEdge;
    adjacencyUndirectedEdge nTemp;
    adjacencyUndirectedEdge nEdgeList[MAX_VERTICES];

    char nTempName[MAX_CHAR];
    char nNames[MAX_VERTICES][MAX_CHAR];

    int nVertexCount = 0;
    int nEdgeCount = 0;

    printf("G = (V,E)\n");

    // Collect vertex names
    for(pVertex = pGraph->pHead; pVertex != NULL; pVertex = pVertex->pNext){
        strcpy(nNames[nVertexCount++], pVertex->nName);
    }

    // Sort vertex names lexicographically
    for(int i = 0; i < nVertexCount - 1; i++){
        for(int j = i + 1; j < nVertexCount; j++){
            if(strcmp(nNames[i], nNames[j]) > 0){
                strcpy(nTempName, nNames[i]);
                strcpy(nNames[i], nNames[j]);
                strcpy(nNames[j], nTempName);
            }
        }
    }

    // Print vertex set
    printf("V = {");
    for(int i = 0; i < nVertexCount; i++){
        if(i > 0){
            printf(", ");
        }
        printf("%s", nNames[i]);
    }
    printf("}\n");

    // Collect undirected edges
    for(pVertex = pGraph->pHead; pVertex != NULL; pVertex = pVertex->pNext){
        for(pEdge = pVertex->pEdgeList; pEdge != NULL; pEdge = pEdge->pNext){
            if(strcmp(pVertex->nName, pEdge->nDest) < 0){
                strcpy(nEdgeList[nEdgeCount].nFirstVertex, pVertex->nName);
                strcpy(nEdgeList[nEdgeCount].nSecondVertex, pEdge->nDest);
                nEdgeList[nEdgeCount].nWeight = pEdge->nWeight;
                nEdgeCount++;
            }
        }

    }

    // Sort edges lexicographically 
    for(int i = 0; i < nEdgeCount - 1; i++){
        for(int j = i + 1; j < nEdgeCount; j++){
            if(strcmp(nEdgeList[i].nFirstVertex, nEdgeList[j].nFirstVertex) > 0 || (strcmp(nEdgeList[i].nFirstVertex, nEdgeList[j].nFirstVertex) == 0 && strcmp(nEdgeList[i].nSecondVertex, nEdgeList[j].nSecondVertex) > 0)){
                nTemp = nEdgeList[i];
                nEdgeList[i] = nEdgeList[j];
                nEdgeList[j] = nTemp;
            }
        }
    }

    // Print edge set
    printf("E = {\n");
    for(int i = 0; i < nEdgeCount; i++){
        printf("    (%s, %s, %d)", nEdgeList[i].nFirstVertex, nEdgeList[i].nSecondVertex, nEdgeList[i].nWeight);
        if(i < nEdgeCount - 1){
            printf(",\n");
        }
    }
    
    if(nEdgeCount == 0){
        printf("\n");
    }
    printf("\n}\n");
}


/*
Purpose: This function frees all memory allocated for the graph's vertices and edges

@param pGraph : adjacencyGraph* - pointer to the graph structure

Returns: void
*/
void freeGraph(adjacencyGraph *pGraph)
{
    adjacencyVertexNode *pVertex;
    adjacencyEdgeNode *pEdge;

    // Loop through each vertex in the graph
    while(pGraph->pHead){
        pVertex = pGraph->pHead;
        pGraph->pHead = pGraph->pHead->pNext;

        // Free all edges in the current vertex's adjacency list
        while(pVertex->pEdgeList){
            pEdge = pVertex->pEdgeList;
            pVertex->pEdgeList = pEdge->pNext;
            free(pEdge);
        }

        //Free the vertex after all edges are freed
        free(pVertex);
    }
}