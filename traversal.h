#ifndef TRAVERSAL_H
#define TRAVERSAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h" //graph header
#include "queue.h" //queue header
#include "stack.h" //stack header

#define MAX_CHAR 257
#define MAX_VERTICES 100

//Function Prototypes
int checkName(char nArr[][MAX_CHAR], int nCount, const char *pTarget);
void lexicographicOrder(char nArr[][MAX_CHAR], int *pCount, const char *pName);
void bfs(adjacencyGraph *pGraph, const char *pStart);
void dfs(adjacencyGraph *pGraph, const char *pStart);
int pathExists(adjacencyGraph *pGraph, const char *pStart, const char *pEnd);

#endif