#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "numberTheory.h"
#include "graphTheory.h"

#define STUDENT_ID "2026-2-60-311"

/* Printed at the top of every group so each screenshot shows the ID. */
static void printHeader(const char *title)
{
    printf("\nCSE106 | Student ID: %s | %s\n", STUDENT_ID, title);
}

static void freeEdgeList(int **edges, int count)
{
    if (edges == NULL) return;
    for (int i = 0; i < count; ++i) free(edges[i]);
    free(edges);
}

static void freeMatrix(int **matrix, int n)
{
    if (matrix == NULL) return;
    for (int i = 0; i < n; ++i) free(matrix[i]);
    free(matrix);
}

static void printMatrix(int **matrix, int n)
{
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) printf("%d ", matrix[i][j]);
        putchar('\n');
    }
}

static void testGCD(void)
{
    printHeader("GCD");
    long long a = 999999999999999989LL, b = 999999999999999983LL;
    printf("GCD(48, 18) = %lld [expected 6]\n", GCD(48, 18));
    printf("GCD(0, 75) = %lld [expected 75]\n", GCD(0, 75));
    printf("GCD(0, 0) = %lld [expected 0]\n", GCD(0, 0));
    printf("GCD(%lld, %lld) = %lld [expected 1]\n", a, b, GCD(a, b));
    printf("GCD(-5, 10) = %lld [expected -1]\n", GCD(-5, 10));
}

static void testIsPrime(void)
{
    printHeader("isPrime");
    printf("isPrime(1) = %d [expected 0]\n", isPrime(1));
    printf("isPrime(97) = %d [expected 1]\n", isPrime(97));
    printf("isPrime(100) = %d [expected 0]\n", isPrime(100));
    printf("isPrime(999999999989) = %d [expected 1]\n",
           isPrime(999999999989LL));
}

static void testNPr(void)
{
    printHeader("nPr");
    printf("nPr(5, 0) = %lld [expected 1]\n", nPr(5, 0));
    printf("nPr(5, 2) = %lld [expected 20]\n", nPr(5, 2));
    printf("nPr(20, 20) = %lld [expected 2432902008176640000]\n",
           nPr(20, 20));
    printf("nPr(-1, 2) = %lld [expected -1]\n", nPr(-1, 2));
}

static void testNCr(void)
{
    printHeader("nCr");
    printf("nCr(5, 0) = %lld [expected 1]\n", nCr(5, 0));
    printf("nCr(5, 5) = %lld [expected 1]\n", nCr(5, 5));
    printf("nCr(10, 3) = %lld [expected 120]\n", nCr(10, 3));
    printf("nCr(60, 30) = %lld [expected 118264581564861424]\n",
           nCr(60, 30));
    printf("nCr(61, 2) = %lld [expected -1]\n", nCr(61, 2));
}

static void testEdgeList(void)
{
    printHeader("createGraph");
    int **edges = createGraph(5, 4);
    if (edges == NULL) {
        printf("createGraph failed.\n");
        return;
    }
    printf("Edge list (N=5, E=4):\n");
    for (int i = 0; i < 4; ++i)
        printf("(%d, %d)\n", edges[i][0], edges[i][1]);
    freeEdgeList(edges, 4);
}

static void testUndirected(int run)
{
    printHeader("Undirected graph");
    int **matrix = createAdjacencyMatrix(5, 6, 0);
    if (matrix == NULL) {
        printf("Allocation or input error.\n");
        return;
    }
    printf("Run %d (N=5, E=6):\n", run);
    printMatrix(matrix, 5);
    printDegree(5, matrix, 0);

    int degreeSum = 0;
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            degreeSum += matrix[i][j];
    printf("Handshaking check: degree sum = %d; 2E = 12\n", degreeSum);
    freeMatrix(matrix, 5);
}

static void testDirected(int run)
{
    printHeader("Directed graph");
    int **matrix = createAdjacencyMatrix(5, 6, 1);
    if (matrix == NULL) {
        printf("Allocation or input error.\n");
        return;
    }
    printf("Run %d (N=5, E=6):\n", run);
    printMatrix(matrix, 5);
    printDegree(5, matrix, 1);

    int inSum = 0, outSum = 0;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            outSum += matrix[i][j];
            inSum += matrix[j][i];
        }
    }
    printf("Check: in-degree sum = %d; out-degree sum = %d; E = 6\n",
           inSum, outSum);
    freeMatrix(matrix, 5);
}

static void testInvalid(void)
{
    printHeader("Invalid input");
    int **invalid = createAdjacencyMatrix(5, 11, 0);
    printf("createAdjacencyMatrix(5, 11, 0): %s [expected NULL]\n",
           invalid == NULL ? "NULL" : "not NULL");
    freeMatrix(invalid, 5);

    int **edges = createGraph(101, 1);
    printf("createGraph(101, 1): %s [expected NULL]\n",
           edges == NULL ? "NULL" : "not NULL");
    freeEdgeList(edges, 1);

    printf("printDegree(5, NULL, 0): ");
    printDegree(5, NULL, 0);
}

int main(void)
{
    srand((unsigned int)time(NULL)); /* Seed once in the user's program. */
    printf("CSE106 PROJECT | Student ID: %s\n", STUDENT_ID);

    testGCD();
    testIsPrime();
    testNPr();
    testNCr();

    testEdgeList();
    testUndirected(1);
    testUndirected(2);
    testDirected(1);
    testDirected(2);
    testInvalid();
    return 0;
}
