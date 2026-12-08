#pragma once
#include <stdint.h>

// указатель на функцию, вычисляющую значение мультипликативной функции на степени простого
typedef int32_t (*mult_func_t)(int32_t p, int32_t k);

// число делителей d(p^k) = k + 1
int32_t divisors_cnt(int32_t p, int32_t k);

// функция Эйлера phi(p^k) = p^(k-1) * (p - 1)
int32_t Euler(int32_t p, int32_t k);

// функция Мёбиуса mu(1) = 1, mu(p) = -1, mu(p^k) = 0 при k >= 2
int32_t Moebius(int32_t p, int32_t k);
