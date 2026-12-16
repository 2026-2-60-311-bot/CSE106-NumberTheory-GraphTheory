#include "graphTheory.h"
#include <stdio.h>
#include <stdlib.h>

static int validGraphSize(int N)
{
    return N >= 1 && N <= 100;
}

static void freeRows(int **array, int rows)
{
    if (array == NULL) return;
    for (int i = 0; i < rows; ++i) free(array[i]);
    free(array);
}

static int **allocateMatrix(int N)
{
    int **matrix = (int **)malloc((size_t)N * sizeof(int *));
    if (matrix == NULL) return NULL;

    for (int i = 0; i < N; ++i) {
        matrix[i] = (int *)calloc((size_t)N, sizeof(int));
        if (matrix[i] == NULL) {
            freeRows(matrix, i);
            return NULL;
        }
    }
    return matrix;
}

/* Lists every possible pair, shuffles the list, and takes the first E.
   This gives no self-loops and no repeated edges. */
static int **makeEdges(int N, int E, int Directed)
{
    int maxEdges = Directed ? N * (N - 1) : N * (N - 1) / 2;
    int **edges = (int **)malloc((E > 0 ? (size_t)E : 1U) * sizeof(int *));
    if (edges == NULL) return NULL;

    for (int i = 0; i < E; ++i) {
        edges[i] = (int *)malloc(2U * sizeof(int));
        if (edges[i] == NULL) {
            freeRows(edges, i);
            return NULL;
        }
    }

    int (*pairs)[2] = (int (*)[2])malloc((maxEdges > 0 ? (size_t)maxEdges : 1U) * sizeof(*pairs));
    if (pairs == NULL) {
        freeRows(edges, E);
        return NULL;
    }

    int count = 0;
    for (int u = 0; u < N; ++u) {
        for (int v = 0; v < N; ++v) {
            if (u == v) continue;
            if (!Directed && v < u) continue;
            pairs[count][0] = u;
            pairs[count][1] = v;
            ++count;
        }
    }

    for (int i = count - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int temp0 = pairs[i][0], temp1 = pairs[i][1];
        pairs[i][0] = pairs[j][0]; pairs[i][1] = pairs[j][1];
        pairs[j][0] = temp0; pairs[j][1] = temp1;
    }

    for (int i = 0; i < E; ++i) {
        edges[i][0] = pairs[i][0];
        edges[i][1] = pairs[i][1];
    }
    free(pairs);
    return edges;
}

int **createGraph(int N, int E)
{
    if (!validGraphSize(N) || E < 0 || E > N * (N - 1) / 2) return NULL;
    return makeEdges(N, E, 0);
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    if (!validGraphSize(N) || (Directed != 0 && Directed != 1) || E < 0) return NULL;
    int maxEdges = Directed ? N * (N - 1) : N * (N - 1) / 2;
    if (E > maxEdges) return NULL;

    int **matrix = allocateMatrix(N);
    if (matrix == NULL) return NULL;

    int **edges = makeEdges(N, E, Directed);
    if (edges == NULL) {
        freeRows(matrix, N);
        return NULL;
    }

    for (int i = 0; i < E; ++i) {
        int u = edges[i][0], v = edges[i][1];
        matrix[u][v] = 1;
        if (!Directed) matrix[v][u] = 1;
    }

    freeRows(edges, E);
    return matrix;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    if (!validGraphSize(N) || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1)) {
        printf("Error: invalid input to printDegree.\n");
        return;
    }

    /* Check the whole matrix first, so no partial output is printed. */
    for (int u = 0; u < N; ++u) {
        if (adjMatrix[u] == NULL) {
            printf("Error: invalid input to printDegree.\n");
            return;
        }
        for (int v = 0; v < N; ++v) {
            if (adjMatrix[u][v] != 0 && adjMatrix[u][v] != 1) {
                printf("Error: adjacency matrix must contain only 0 or 1.\n");
                return;
            }
        }
    }

    for (int u = 0; u < N; ++u) {
        int outDegree = 0, inDegree = 0;
        for (int v = 0; v < N; ++v) {
            outDegree += adjMatrix[u][v];
            inDegree += adjMatrix[v][u];
        }

        if (Directed) {
            printf("Node %d: in-degree = %d, out-degree = %d\n",
                   u, inDegree, outDegree);
        } else {
            printf("Node %d: degree = %d\n", u, outDegree);
        }
    }
}
