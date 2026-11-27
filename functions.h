#pragma once
#include <stdint.h>

// Указатель на функцию, вычисляющую значение мультипликативной функции на степени простого: f(p, k) = f(p^k)
typedef int32_t (*mult_func_t)(int32_t p, int32_t k);

// Число делителей для p^k: d(p^k) = k + 1
int32_t divisors_cnt(int32_t p, int32_t k);

// Функция Эйлера для p^k: phi(p^k) = p^(k-1) * (p - 1), при k == 0: phi(1) = 1
int32_t Euler(int32_t p, int32_t k);

// Функция Мёбиуса для p^k: mu(1) = 1, mu(p) = -1, mu(p^k) = 0 при k >= 2
int32_t Moebius(int32_t p, int32_t k);
