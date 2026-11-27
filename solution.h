#pragma once
#include "vec_int.h"
#include "functions.h"
#include <stdint.h>

// Решето Эратосфена: возвращает вектор всех простых чисел <= n
vec_int *Eratosphene(int32_t n);

// Задание 48: Вычисление дзета-функции Римана по определению (через сумму ряда)
// zeta(s) = sum_{k=1}^inf 1 / k^s с заданной точностью eps
double dzeta_def(double s, double eps);

// Задание 48: Вычисление дзета-функции Римана через произведение Эйлера
// zeta(s) = prod_{p prime} 1 / (1 - p^(-s)) с заданной точностью eps
// Если primes != NULL, используются переданные простые числа.
// Если primes == NULL, необходимые простые числа вычисляются автоматически.
double dzeta_Euler(double s, vec_int *primes, double eps);

// Задание 49: Модифицированное решето для мультипликативной функции f(p, k) = f(p^k).
// Создает таблицу result размера (n + 1), содержащую значения функции на степенях простых чисел.
int sieve(uint32_t n, vec_int **result, mult_func_t f);

// Разложение числа x на степени простых сомножителей: x = p1^a1 * p2^a2 * ...
// В вектор result записываются значения сомножителей p_i^a_i
int factorize(int32_t x, vec_int **result);

// Вычисление значения функции для числа x через предрасчитанную таблицу решета
int sieve_compute(const vec_int *sieve_table, int32_t x, int32_t *value);

// Вспомогательный алгоритм: линейное решето минимальных простых делителей (SPF)
// Позволяет факторизовать любое число x <= n за O(log x) без делений
int sieve_spf(uint32_t n, int32_t **min_prime, vec_int **primes);

// Быстрое вычисление значения любой мультипликативной функции f через массив SPF
int compute_via_spf(const int32_t *min_prime, int32_t x, mult_func_t f, int32_t *value);
