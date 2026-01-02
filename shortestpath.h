// shortestpath.h
#ifndef SHORTESTPATH_H
#define SHORTESTPATH_H

#include <stdio.h>
#include <string.h>
#include <limits.h>

#include "graph.h"  //graph header
#include "heaps.h"  //heaps header

#define MAX_DIJK_PATH 100

//Function Prototypes
void printShortestPath(adjacencyGraph *pGraph, const char *pStart, const char *pEnd);

#endif
