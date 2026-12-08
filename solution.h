#pragma once
#include "functions.h"
#include "vec_int.h"
#include <stdint.h>

// Решето Эратосфена: возвращает вектор всех простых чисел <= n
vec_int *Eratosphene(int32_t n);

double dzeta_def(double s, double eps);
// Если primes != NULL, используются переданные простые числа.
// Если primes == NULL, необходимые простые числа вычисляются автоматически.
double dzeta_Euler(double s, vec_int *primes, double eps);
// Создает таблицу result размера (n + 1), содержащую значения функции на степенях простых чисел.
int sieve(uint32_t n, vec_int **result, mult_func_t f);

// Разложение числа x на степени простых через основную теорему арифметики
// в вектор result записываются значения сомножителей p_i^a_i
int factorize(int32_t x, vec_int **result);

// вычисление значения функции для числа x через предрасчитанную таблицу решета
int sieve_compute(const vec_int *sieve_table, int32_t x, int32_t *value);

// линейное решето минимальных простых делителей if x<n -> O(log x)
int sieve_spf(uint32_t n, int32_t **min_prime, vec_int **primes);

//,ыстрое вычисление значения мультипликативной функции через SPF
int compute_via_spf(const int32_t *min_prime, int32_t x, mult_func_t f, int32_t *value);
