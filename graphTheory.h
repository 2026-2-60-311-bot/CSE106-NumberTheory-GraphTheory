#ifndef GRAPH_THEORY_H
#define GRAPH_THEORY_H

/* Creates E distinct random undirected edges among N nodes.
   Parameters: 1<=N<=100; 0<=E<=N(N-1)/2.
   Returns: heap-allocated E-by-2 int array, or NULL on invalid input/allocation failure.
   Free each row and then the outer pointer when finished. */
int **createGraph(int N, int E);

/* Creates an N-by-N random adjacency matrix.
   Directed must be 0 (undirected) or 1 (directed).
   Parameters: 1<=N<=100; E<=N(N-1)/2 if undirected, else E<=N(N-1).
   Returns: heap-allocated matrix, or NULL on invalid input/allocation failure.
   Free each row and then the outer pointer when finished. */
int **createAdjacencyMatrix(int N, int E, int Directed);

/* Prints node degrees from an N-by-N adjacency matrix.
   Directed=0 prints degree; Directed=1 prints in-degree and out-degree.
   Invalid arguments/matrix values produce an error message. */
void printDegree(int N, int **adjMatrix, int Directed);

#endif
