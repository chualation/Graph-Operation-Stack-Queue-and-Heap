#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "stack.c"          //stack source file
#include "queue.c"          //queue source file
#include "heaps.c"          //heaps source file
#include "graph.c"          //graph source file
#include "traversal.c"      //traversal source file
#include "MST.c"            //MST source file
#include "shortestpath.c"   //shortest path source file

#define MAX_LINE 100
#define MAX_CHAR 257

/*
Purpose: This function extracts the next token from a given string

@param pLine : char* - input string to analyze
@param pIndex : int* -  pointer to the current index of the string
@param pToken : char* - buffer to store the extracted stoken

Returns: 1 - extracted, 0 -  not extracted
*/
int getNextToken(char *pLine, int *pIndex, char *pToken)
{
    int i = 0;

    //Skips the leading spaces before the next token
    while(pLine[*pIndex] == ' '){
        (*pIndex)++;
    }

    //Copies a character until the next space, newline or the end of a string
    while(pLine[*pIndex] != ' ' && pLine[*pIndex] != '\0' && pLine[*pIndex] != '\n'){
        pToken[i++] = pLine[(*pIndex)++];
    }

    //To terminate the token (NULL)
    pToken[i] = '\0';

    //
    return i > 0;
}


/*
Purpose: This is the main function of the program

@param  

Returns: 0
*/
int main(){
    adjacencyGraph myGraph;                                                                 // graph structure
    char nLine[MAX_LINE];                                                                   // buffer to store input
    char nToken1[MAX_CHAR], nToken2[MAX_CHAR], nToken3[MAX_CHAR], nTokenWeight[MAX_CHAR];   // buffer to store tokens

    int nWeight;    // edge's weight
    int nDone = 0;  // control flag
    int nIndex;     // index for token
    int nCommand;   // to store the input command number

    //Initialize the graph structure
    initializeGraph(&myGraph);

    //Read commands until 11(exit)
    while(!nDone && fgets(nLine, sizeof(nLine), stdin)){
        nCommand = 0;
        nIndex = 0;

        //Get the first command number
        if(!getNextToken(nLine, &nIndex, nToken1)){
            continue;
        }

        //Convert string to integer
        nCommand = atoi(nToken1);

        switch(nCommand){
            case 1: // Add a vertex
                if(getNextToken(nLine, &nIndex, nToken2)){  
                    addVertex(&myGraph, nToken2);
                }
                break;

            case 2: // Add an edge 
                if(getNextToken(nLine, &nIndex, nToken2) && getNextToken(nLine, &nIndex, nToken3) && getNextToken(nLine, &nIndex, nTokenWeight)){
                    nWeight = atoi(nTokenWeight);   //Convert weight to integer
                    if(nWeight >= 1 && nWeight <= 100){
                        addEdge(&myGraph, nToken2, nToken3, nWeight);
                    }
                }
                break;

            case 3: // Get the degree of a vertex
                if(getNextToken(nLine, &nIndex, nToken2)){
                    printf("%d\n", getDegree(&myGraph, nToken2));
                }
                printf("\n");
                break;

            case 4: // To check if an edge exists
                if(getNextToken(nLine, &nIndex, nToken2) &&
                    getNextToken(nLine, &nIndex, nToken3)) {
                    printf("%d\n", edgeExists(&myGraph, nToken2, nToken3));
                }
                printf("\n");
                break;

            case 5: // BFS
                if (getNextToken(nLine, &nIndex, nToken2)) {
                    bfs(&myGraph, nToken2);
                    
                }
                printf("\n");
                break;

            case 6: // DFS
                if(getNextToken(nLine, &nIndex, nToken2)){
                    dfs(&myGraph, nToken2);
                }
                printf("\n");
                break;

            case 7: // To check if path exists
                if (getNextToken(nLine, &nIndex, nToken2) &&
                    getNextToken(nLine, &nIndex, nToken3)) {
                    printf("%d\n", pathExists(&myGraph, nToken2, nToken3));
                }
                printf("\n");
                break;

            case 8: // MST
                printMST(&myGraph);
                printf("\n");
                break;

            case 9: // Shortest Path
                if(getNextToken(nLine, &nIndex, nToken2) && getNextToken(nLine, &nIndex, nToken3)) {
                    printShortestPath(&myGraph, nToken2, nToken3);
                }
                printf("\n");
                break;

            case 10: // Print Graph
                printGraph(&myGraph);
                printf("\n");
                break;

            case 11: // Exit
                nDone = 1;
                break;

            default: // Do nothing for invalid inputs
                break;
        }
    }
    //Free all allocated memory before exiting
    freeGraph(&myGraph);

    return 0;
}

