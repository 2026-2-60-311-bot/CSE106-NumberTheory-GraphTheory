#include "numberTheory.h"

#define GCD_LIMIT 1000000000000000000LL /* 10^18 */
#define PRIME_LIMIT 1000000000000LL     /* 10^12 */

long long GCD(long long a, long long b)
{
    if (a < 0 || b < 0 || a > GCD_LIMIT || b > GCD_LIMIT) {
        return -1;
    }

    /* Euclidean algorithm: gcd(a, b) = gcd(b, a % b) */
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

bool isPrime(long long n)
{
    if (n < 2 || n > PRIME_LIMIT) {
        return false;
    }
    if (n % 2 == 0) {
        return n == 2;
    }
    /* Only odd divisors up to the square root are needed. */
    for (long long divisor = 3; divisor <= n / divisor; divisor += 2) {
        if (n % divisor == 0) {
            return false;
        }
    }
    return true;
}

long long nPr(int n, int r)
{
    if (n < 0 || r < 0 || n > 20) {
        return -1;
    }
    if (r > n) {
        return 0;
    }

    long long result = 1;
    for (int i = 0; i < r; ++i) {
        result *= (n - i);
    }
    return result;
}

long long nCr(int n, int r)
{
    if (n < 0 || r < 0 || n > 60) {
        return -1;
    }
    if (r > n) {
        return 0;
    }

    if (r > n - r) {
        r = n - r;
    }

    /* After step i, result equals C(n-r+i, i), so division is exact. */
    long long result = 1;
    for (int i = 1; i <= r; ++i) {
        result = result * (n - r + i) / i;
    }
    return result;
}
