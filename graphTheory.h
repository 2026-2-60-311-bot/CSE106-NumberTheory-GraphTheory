#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H

#include <stdbool.h>

/*
 * Finds the greatest common divisor of a and b using the Euclidean algorithm.
 * Parameters: a, b (0 <= a, b <= 10^18).
 * Returns: the GCD; GCD(0, 0) returns 0, and -1 for out-of-range input.
 */
long long GCD(long long a, long long b);

/*
 * Checks whether n is a prime number.
 * Parameter: n (0 <= n <= 10^12).
 * Returns: true if n is prime; false if n < 2 or n is above the limit.
 */
bool isPrime(long long n);

/*
 * Calculates the number of permutations of r items selected from n.
 * Parameters: n, r (0 <= r <= n <= 20).
 * Returns: nPr; 0 if r > n; -1 for negative input or n > 20.
 */
long long nPr(int n, int r);

/*
 * Calculates the number of combinations of r items selected from n.
 * Parameters: n, r (0 <= r <= n <= 60).
 * Returns: nCr; 0 if r > n; -1 for negative input or n > 60.
 */
long long nCr(int n, int r);

#endif
