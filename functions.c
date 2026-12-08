#include "functions.h"

// Число делителей числа p^k равно k + 1 (делители: p^0, p^1, ..., p^k)
int32_t divisors_cnt(int32_t p, int32_t k) {
    (void)p;
    if (k < 0) {
        return 0;
    }
    return k + 1;
}

int32_t Euler(int32_t p, int32_t k) {
    if (k <= 0) {
        return 1;
    }
    int64_t res = 1;
    for (int32_t i = 1; i < k; ++i) {
        res *= p;
    }
    return (int32_t)(res * (p - 1));
}

int32_t Moebius(int32_t p, int32_t k) {
    (void)p;
    if (k == 0) {
        return 1;
    } else if (k == 1) {
        return -1;
    }
    return 0;
}
