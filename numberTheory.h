
#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H

#include <stdbool.h>

/*
 * Finds the greatest common divisor using Euclidean algorithm.
 * Parameters: a, b (0 <= a, b <= 10^18).
 * Returns: GCD; GCD(0, 0) returns 0; -1 for invalid input.
 */
long long GCD(long long a, long long b);

/*
 * Checks whether n is a prime number.
 * Parameter: n (0 <= n <= 10^12).
 * Returns: true if prime; false otherwise.
 */
bool isPrime(long long n);

/*
 * Calculates permutations.
 * Parameters: 0 <= r <= n <= 20.
 * Returns: nPr; 0 if r > n; -1 for invalid input.
 */
long long nPr(int n, int r);

/*
 * Calculates combinations.
 * Parameters: 0 <= r <= n <= 60.
 * Returns: nCr; 0 if r > n; -1 for invalid input.
 */
long long nCr(int n, int r);

#endif
