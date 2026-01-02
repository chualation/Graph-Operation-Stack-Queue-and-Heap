#ifndef MST_H
#define MST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "graph.h" //graph header
#include "heaps.h" //heaps header

#define MAX_CHAR 257
#define MAX_MST 100

/*
Purpose: Represents an undirected edge with weight between two vertices in MST

@ nFirstVertex : one endpoint of the edge
@ nSecondVertex : the other endpoint
@ nWeight : weight of the edge
*/
typedef struct MSTEdge{
    char nFirstVertex[MAX_CHAR];
    char nSecondVertex[MAX_CHAR];
    int nWeight;
}MSTEdge;

//Function Prototypes
int getMinVertex(int nChecked[], int nWeight[], char nName[][MAX_CHAR], int nCount);
void printMST(adjacencyGraph *pGraph);

#endif