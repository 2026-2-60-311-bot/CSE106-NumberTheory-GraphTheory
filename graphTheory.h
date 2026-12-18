
#ifndef GRAPH_THEORY_H
#define GRAPH_THEORY_H

/*
 * Creates a random undirected graph as an edge list.
 * Parameters: N = number of vertices, E = number of edges.
 * Returns: pointer to edge list, or NULL on invalid input/allocation failure.
 * Limits: 1 <= N <= 100, 0 <= E <= N(N-1)/2.
 */
int **createGraph(int N, int E);

/*
 * Creates a random adjacency matrix.
 * Parameters: N = vertices, E = edges, Directed = 0 (undirected) or 1 (directed).
 * Returns: pointer to adjacency matrix, or NULL on invalid input/allocation failure.
 * Limits: 1 <= N <= 100.
 */
int **createAdjacencyMatrix(int N, int E, int Directed);

/*
 * Prints the degree information of each vertex.
 * Parameters: N = number of vertices, adjMatrix = adjacency matrix,
 * Directed = 0 (undirected) or 1 (directed).
 * Returns: nothing (void).
 */
void printDegree(int N, int **adjMatrix, int Directed);

#endif
