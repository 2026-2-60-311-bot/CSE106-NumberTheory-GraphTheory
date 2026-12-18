#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H

#include <stdbool.h>

/* Greatest common divisor using the Euclidean algorithm.
   Parameters: a, b (0 <= a,b <= 10^18).
   Returns: non-negative GCD; GCD(0,0) is 0;
   -1 if either value is outside the limits. */
long long GCD(long long a, long long b);

/* Tests whether n is prime.
   Parameter: n (0 <= n <= 10^12).
   Returns: true if n is prime; false otherwise, including
   n < 2 and n above the limit (not tested). */
bool isPrime(long long n);

/* Counts permutations of r objects selected from n.
   Parameters: 0 <= r <= n <= 20.
   Returns: nPr; returns 0 if r>n and -1 for negative inputs or n>20. */
long long nPr(int n, int r);

/* Counts combinations of r objects selected from n.
   Parameters: 0 <= r <= n <= 60.
   Returns: nCr; returns 0 if r>n and -1 for negative inputs or n>60. */
long long nCr(int n, int r);

#endif
