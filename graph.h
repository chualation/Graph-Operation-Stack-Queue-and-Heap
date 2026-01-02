#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_CHAR 257

/*
Purpose: Represents a single edge in the adjacency list

@ nDest  : name of the destination vertex
@ nWeight: weight/cost of the edge
@ pNext  : pointer to the next edge in the list
*/
typedef struct adjacencyEdgeNode {
    char nDest[MAX_CHAR];
    int nWeight;
    struct adjacencyEdgeNode *pNext;
}adjacencyEdgeNode;


/*
Purpose: Represents a single vertex in the adjacency list

@ nName    : name/label of the vertex
@ pEdgeList: pointer to the head of its edge list
@ pNext    : pointer to the next vertex in the list
*/
typedef struct adjacencyVertexNode {
    char nName[MAX_CHAR];
    adjacencyEdgeNode *pEdgeList;
    struct adjacencyVertexNode *pNext;
}adjacencyVertexNode;


/*
Purpose: Represents the overall graph structure

@ pHead: pointer to the head of the vertex list
*/
typedef struct adjacencyGraph {
    adjacencyVertexNode *pHead;
}adjacencyGraph;


/*
Purpose: Represents a single undirected edge between two vertices

@ nFirstVertex  : name of the first vertex
@ nSecondVertex : name of the second vertex
@ nWeight       : weight of the edge
*/
typedef struct adjacencyUndirectedEdge{
    char nFirstVertex[MAX_CHAR];
    char nSecondVertex[MAX_CHAR];
    int nWeight;
}adjacencyUndirectedEdge;

// Function Prototypes
void initializeGraph(adjacencyGraph *pGraph);
adjacencyVertexNode* findVertex(adjacencyGraph *pGraph, const char *pName);
int addVertex(adjacencyGraph *pGraph, const char *pName);
int addEdge(adjacencyGraph *pGraph, const char *pStart, const char *pEnd, int nWeight);
int edgeExists(adjacencyGraph *pGraph, const char *pStart, const char *pEnd);
int getDegree(adjacencyGraph *pGraph, const char *pName);
void printGraph(adjacencyGraph *pGraph);
void freeGraph(adjacencyGraph *pGraph);

#endif
