#include "traversal.h" //traversal header


/*
Purpose: This function checks if a given name already exists in a 2D array

@param nArr : char - array of strings to search
@param nCount : int - current number of items in the array
@param pTarget : const char* - the string to search for

Returns: 1 - exists, 0 - does not exists
*/
int checkName(char nArr[][MAX_CHAR], int nCount, const char *pTarget)
{
    //Loop through the array
    for(int i = 0; i < nCount; i++){
        //Compare current entry with target string
        if(strcmp(nArr[i], pTarget) == 0){
            //Return 1 if match is found
            return 1;
        }
    }
    return 0;
}


/*
Purpose: This function inserts a name into the 2D array

@param nArr : char - array of strings
@param pCount : int* - pointer to the count of names currently in the array
@param pName : const char* - name to be inserted

Returns: void
*/
void lexicographicOrder(char nArr[][MAX_CHAR], int *pCount, const char *pName)
{
    int i = *pCount;
    int j;

    //Adds the new name to the end
    strcpy(nArr[i], pName); 

    //Increment the count of names
    (*pCount)++;

    //Shift elements until the new name is placed in the right position
    for(i = 1; i < *pCount; i++){
        for(j = i; j > 0 && strcmp(nArr[j], nArr[j - 1]) < 0; j--){
            //Swap
            char temp[MAX_CHAR];
            strcpy(temp, nArr[j]);
            strcpy(nArr[j], nArr[j - 1]);
            strcpy(nArr[j - 1], temp);
        }
    }
}


/*
Purpose: This function performs a Breadth-First Search (BFS) on the graph 

@param pGraph : adjacencyGraph* - pointer to the graph
@param pStart : const char* - name of the starting vertex

Returns: void
*/
void bfs(adjacencyGraph *pGraph, const char *pStart)
{
    singlyLinkedQueue nQueue;                   // a queue to manage BFS
    initializeLinkedQueue(&nQueue);             // initialize the queue

    adjacencyVertexNode *pVertex;               // pointer to current vertex
    adjacencyEdgeNode *pEdge;                   // pointer to current edge

    char bfsOrder[MAX_VERTICES][MAX_CHAR];      // stores the order of BFS
    char nChild[MAX_VERTICES][MAX_CHAR];        // stores children 
    char inQueue[MAX_VERTICES][MAX_CHAR];       // to track which vertices are already in the queue
    char treeEdges[MAX_VERTICES][2][MAX_CHAR];  // stores BFS tree edges

    char *pCurr, *pChild;      // current vertex and child 
    int nOrderCount = 0;       // number of vertices visted
    int inQueueCount = 0;      // count of vertices currently in queue
    int nChildCount = 0;       // count of child
    int edgeCount = 0;         // count of tree edges

    //Initialize the arrays
    for(int i = 0; i < MAX_VERTICES; i++){
        bfsOrder[i][0] = '\0';
        inQueue[i][0] = '\0';
        treeEdges[i][0][0] = '\0';
        treeEdges[i][1][0] = '\0';
    }

    // Enqueue the starting vertex 
    enqueueLinkedQueue(&nQueue, pStart);
    strcpy(inQueue[inQueueCount++], pStart);

    // While not empty, loop
    while(!isEmptyLinkedQueue(&nQueue)){
        // Reset child counter 
        nChildCount = 0;

        // Get the front of the queue
        pCurr = dequeueLinkedQueue(&nQueue);

        // Add current to bfs order if not visited yet
        if(!checkName(bfsOrder, nOrderCount, pCurr)){
            strcpy(bfsOrder[nOrderCount++], pCurr);
        }

        // Find the vertex that matches the current name
        pVertex = findVertex(pGraph, pCurr);

        // Collect all childrens and sort in lexicographiocal order
        for(pEdge = pVertex->pEdgeList; pEdge != NULL; pEdge = pEdge->pNext){
            lexicographicOrder(nChild, &nChildCount, pEdge->nDest);
        }

        // Enqueue children and record tree edges
        for(int i = 0; i < nChildCount; i++){
            pChild = nChild[i];

            // If not visited/not in queue, enqueue
            if(!checkName(bfsOrder, nOrderCount, pChild) && !checkName(inQueue, inQueueCount, pChild)){
                enqueueLinkedQueue(&nQueue, pChild);

                // mark as enqueued
                strcpy(inQueue[inQueueCount++], pChild);

                // Save as tree edge (child, parent)
                strcpy(treeEdges[edgeCount][0], pChild);
                strcpy(treeEdges[edgeCount][1], pCurr);
                edgeCount++;
            }
        }

        // Free the dequeued string
        free(pCurr);
    }

    // Print the BFS order
    for(int i = 0; i < nOrderCount; i++){
        printf("%s\n", bfsOrder[i]);
    }

    // Free memeory used by the queue
    clearLinkedQueue(&nQueue);
}


/*
Purpose: This function performs a Depth-First Search (DFS) on the graph 

@param pGraph : adjacencyGraph* - pointer to the graph
@param pStart : const char* - name of the starting vertex

Returns: void
*/
void dfs(adjacencyGraph *pGraph, const char *pStart)
{
    singlyLinkedStack nStack;                       // a stack to manage DFS
    initializeLinkedStack(&nStack);                 // initialize the stack

    adjacencyVertexNode *pVertex;                   // pointer to current vertex
    adjacencyEdgeNode *pEdge;                       // pointer to current edge

    char dfsOrder[MAX_VERTICES][MAX_CHAR];          // stores the order of DFS
    char visited[MAX_VERTICES][MAX_CHAR];           // to track visited vertices
    char treeEdges[MAX_VERTICES][2][MAX_CHAR];      // stores DFS tree edges (child, parent)
    char nChild[MAX_VERTICES][MAX_CHAR];            // stores current child

    char *pRemove;          // temporary pointer to pop the stack
    int nOrderCount = 0;    // number of vertices in DFS order
    int visitedCount = 0;   // number of visited vertices
    int edgeCount = 0;      // number of tree edges
    int nFound = 0;         // flag

    // Initialize arrays
    for(int i = 0; i < MAX_VERTICES; i++){
        dfsOrder[i][0] = '\0';
        visited[i][0] = '\0';
        treeEdges[i][0][0] = '\0';
        treeEdges[i][1][0] = '\0';
    }

    // Push the starting vertex onto the stack
    char startCopy[MAX_CHAR];
    strcpy(startCopy, pStart);
    pushLinkedStack(&nStack, startCopy);

    // Mark the start as visited
    strcpy(visited[visitedCount++], pStart);

    // while not empty, loop
    while(!emptyLinkedStack(&nStack)){
        nFound = 0;

        // Peek the top element of the stack
        char *pCurr = peekLinkedStack(&nStack);

        // Add the current vertex to the DFS order if not yet already in the order
        if(!checkName(dfsOrder, nOrderCount, pCurr)){
            strcpy(dfsOrder[nOrderCount++], pCurr);
        }

        // Find the vertex by name
        pVertex = findVertex(pGraph, pCurr);
        if(pVertex == NULL){
            char *pPop = popLinkedStack(&nStack);
            free(pPop);
            continue;
        }

        // collect and sort children in lexicographic order
        int nChildCount = 0;
        for(pEdge = pVertex->pEdgeList; pEdge != NULL; pEdge = pEdge->pNext){
            lexicographicOrder(nChild, &nChildCount, pEdge->nDest);
        }

        // Visit each children in reverse order
        for(int i = nChildCount - 1; i >= 0; i--){
            char *pChild = nChild[i];

            // If child is unvisited, push to stack
            if(!checkName(visited, visitedCount, pChild)){
                char pushCopy[MAX_CHAR];
                strcpy(pushCopy, pChild);
                pushLinkedStack(&nStack, pushCopy);

                // Mark as visited
                strcpy(visited[visitedCount++], pChild);

                // Save DFS tree edge (child, parent)
                strcpy(treeEdges[edgeCount][0], pChild);
                strcpy(treeEdges[edgeCount][1], pCurr);
                edgeCount++;
                nFound = 1;
            }
        }

        // If no unvisited children, go back
        if(!nFound){
            pRemove = popLinkedStack(&nStack);
            free(pRemove);
        }
    }

    // Print DFS order
    for(int i = 0;   i < nOrderCount; i++){
        printf("%s\n", dfsOrder[i]);
    }

    // Free memeory used by the stack
    clearLinkedStack(&nStack);
}


/*
Purpose: This function checks if there exists a path from a starting vertex to an ending vertex in the graph using BFS traversal

@param pGraph : adjacencyGraph* - pointer to the graph
@param pStart : const char* - name of the start vertex
@param pEnd : const char* - name of the destination vertex

Returns: 1 - exists, 0 - does not exists
*/
int pathExists(adjacencyGraph *pGraph, const char *pStart, const char *pEnd)
{
    singlyLinkedQueue nQueue;                   //queue for BFS
    initializeLinkedQueue(&nQueue);             //initiliaze queue

    adjacencyVertexNode *pVertex;               //current vertex 
    adjacencyEdgeNode *pEdge;                   //current edge

    char nChecked[MAX_VERTICES][MAX_CHAR];      //visited vertices
    char nParent[MAX_VERTICES][MAX_CHAR];       //stores parent
    char nChildList[MAX_VERTICES][MAX_CHAR];    //stores children
    char inQueue[MAX_VERTICES][MAX_CHAR];       //to track is a node is already enqueued

    char *pCurr;    //pointer to current dequeued vertex
    char *pChild;   //pointer to child

    int nCheckCount = 0;    //vertices count
    int inQueueCount = 0;   //count of vertices currently in queue
    int nChildCount = 0;    //child count


    // Initialize all arrays to empty
    for(int i = 0; i < MAX_VERTICES; i++){
        nChecked[i][0] = '\0';
        nParent[i][0] = '\0';
        inQueue[i][0] = '\0';
    }

    // Enqueue starting vertex
    enqueueLinkedQueue(&nQueue, pStart);

    // Mark as in the queue
    strcpy(inQueue[inQueueCount++], pStart);


    // while not empty, loop
    while(!isEmptyLinkedQueue(&nQueue)){
        nChildCount = 0;

        // Dequeue the current vertex
        pCurr = dequeueLinkedQueue(&nQueue);

        // Mark as visited 
        if(!checkName(nChecked, nCheckCount, pCurr)){
            strcpy(nChecked[nCheckCount++], pCurr);
        }

        // If the current vertex i the destination, set path to exit
        if(strcmp(pCurr, pEnd) == 0){
            free(pCurr);
            clearLinkedQueue(&nQueue);
            return 1;
        }

        //Look for the vertex in the graph
        pVertex = findVertex(pGraph, pCurr);
        if(!pVertex){
            free(pCurr);
            continue;
        }

        // Collect children and sort lexicographically
        for(pEdge = pVertex->pEdgeList; pEdge != NULL; pEdge = pEdge->pNext){
            lexicographicOrder(nChildList, &nChildCount, pEdge->nDest);
        }

        // traverse through the sorted children
        for(int i = 0; i < nChildCount; i++){
            pChild = nChildList[i];

            //If not visited and not in queue, add to queue
            if(!checkName(nChecked, nCheckCount, pChild) && !checkName(inQueue, inQueueCount, pChild)){
                enqueueLinkedQueue(&nQueue, pChild);
                strcpy(inQueue[inQueueCount++], pChild);
                strcpy(nParent[nCheckCount], pCurr);
            }
        }

        //Clean up memoery after each dequeue
        free(pCurr);
    }

    //No path found after full BFS traveral
    clearLinkedQueue(&nQueue);

    return 0; 
}