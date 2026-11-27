#include "solution.h"
#include "vec_int.h"
#include "functions.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// Быстрое решето Эратосфена для нахождения всех простых чисел <= n
vec_int *Eratosphene(int32_t n) {
    if (n < 2) {
        return vec_int_init(0, 0);
    }

    uint8_t *is_prime = (uint8_t *)malloc((size_t)n + 1);
    if (!is_prime) {
        return NULL;
    }
    memset(is_prime, 1, (size_t)n + 1);
    is_prime[0] = 0;
    is_prime[1] = 0;

    for (int64_t i = 2; i * i <= n; ++i) {
        if (is_prime[i]) {
            for (int64_t j = i * i; j <= n; j += i) {
                is_prime[j] = 0;
            }
        }
    }

    // Подсчитаем примерное количество простых чисел (теорема о распределении простых чисел)
    vec_int *res = vec_int_init(0, 0);
    if (!res) {
        free(is_prime);
        return NULL;
    }

    for (int32_t i = 2; i <= n; ++i) {
        if (is_prime[i]) {
            vec_int_push(res, i);
        }
    }

    free(is_prime);
    return res;
}

// Задание 48: Дзета-функция по определению (ряд Дирихле)
// Оценка остатка: R_N = sum_{k=N+1}^inf 1/k^s < int_N^inf x^(-s) dx = 1 / ((s - 1) * N^(s - 1))
// Требуем R_N <= eps ==> N >= (1 / (eps * (s - 1)))^(1 / (s - 1))
double dzeta_def(double s, double eps) {
    if (s <= 1.0 || eps <= 0.0) {
        return -1.0;
    }

    double power = 1.0 / (s - 1.0);
    double target = 1.0 / (eps * (s - 1.0));
    double n_terms_dbl = ceil(pow(target, power));

    // Защита от переполнения времени выполнения при s очень близком к 1
    int64_t max_allowed = 50000000; // 50 млн слагаемых
    int64_t N = (int64_t)n_terms_dbl;
    if (N < 1) {
        N = 1;
    }
    if (N > max_allowed) {
        N = max_allowed;
    }

    // Обратный порядок суммирования (от меньших членов к большим)
    // минимизирует погрешность машинного округления с плавающей точкой
    double res = 0.0;
    for (int64_t k = N; k >= 1; --k) {
        res += 1.0 / pow((double)k, s);
    }

    return res;
}

// Задание 48: Дзета-функция через произведение Эйлера
// prod_{p prime} 1 / (1 - p^(-s)) = prod_{p prime} p^s / (p^s - 1)
// Ошибка усечения произведения по простым p <= M не превосходит хвоста ряда sum_{n=M+1}^inf 1/n^s < 1/((s-1)*M^(s-1))
double dzeta_Euler(double s, vec_int *primes, double eps) {
    if (s <= 1.0 || eps <= 0.0) {
        return -1.0;
    }

    vec_int *local_primes = NULL;
    if (!primes) {
        // Автоматический расчет необходимой границы для простых чисел
        double power = 1.0 / (s - 1.0);
        double target = 1.0 / (eps * (s - 1.0));
        double bound = ceil(pow(target, power));
        if (bound > 10000000.0) {
            bound = 10000000.0; // ограничение для 10^7
        }
        if (bound < 2.0) {
            bound = 2.0;
        }
        local_primes = Eratosphene((int32_t)bound);
        if (!local_primes) {
            return -1.0;
        }
        primes = local_primes;
    }

    double res = 1.0;
    int32_t count = vec_int_get_size(primes);
    for (int32_t i = 0; i < count; ++i) {
        int32_t p = 0;
        vec_int_get(primes, i, &p);
        double ps = pow((double)p, s);
        // p^s / (p^s - 1) численно устойчивее, чем 1 / (1 - p^(-s))
        res *= (ps / (ps - 1.0));
    }

    if (local_primes) {
        vec_int_destroy(local_primes);
    }

    return res;
}

// Задание 49: Модифицированное решето для мультипликативной функции f
// Таблица result[j] будет содержать f(p^k) для всех prime powers j = p^k <= n
int sieve(uint32_t n, vec_int **result, mult_func_t f) {
    if (!result || !f) {
        return 1;
    }

    *result = vec_int_init((int32_t)n + 1, 0);
    if (!*result) {
        return 2;
    }

    vec_int *primes = Eratosphene((int32_t)n);
    if (!primes) {
        vec_int_destroy(*result);
        *result = NULL;
        return 3;
    }

    // Для мультипликативных функций f(1) = 1
    vec_int_set(*result, 1, 1);

    int32_t primes_count = vec_int_get_size(primes);
    for (int32_t i = 0; i < primes_count; ++i) {
        int32_t prime = 0;
        vec_int_get(primes, i, &prime);

        int32_t k = 1;
        // Проходим по всем степеням простого числа p^k <= n
        for (int64_t j = prime; j <= (int64_t)n; j *= prime) {
            // КЛЮЧЕВОЕ ИСПРАВЛЕНИЕ: передаем само простое число prime и показатель k,
            // чтобы f(prime, k) правильно вычисляла f(p^k)
            int32_t val = f(prime, k);
            vec_int_set(*result, (int32_t)j, val);
            ++k;
        }
    }

    vec_int_destroy(primes);
    return 0;
}

// Разложение числа x на взаимно простые степени простых делителей: x = p1^a1 * p2^a2 * ...
// В вектор result помещаются значения p_i^a_i
int factorize(int32_t x, vec_int **result) {
    if (!result || x <= 0) {
        return 1;
    }

    *result = vec_int_init(0, 0);
    if (!*result) {
        return 2;
    }

    if (x == 1) {
        return 0;
    }

    for (int64_t i = 2; i * i <= x; ++i) {
        if (x % (int32_t)i == 0) {
            int32_t div = 1;
            while (x % (int32_t)i == 0) {
                x /= (int32_t)i;
                div *= (int32_t)i;
            }
            if (vec_int_push(*result, div) != 0) {
                vec_int_destroy(*result);
                *result = NULL;
                return 3;
            }
        }
    }

    if (x > 1) {
        if (vec_int_push(*result, x) != 0) {
            vec_int_destroy(*result);
            *result = NULL;
            return 3;
        }
    }

    return 0;
}

// Вычисление значения мультипликативной функции f(x) по предрасчитанной таблице решета:
// f(x) = f(p1^a1) * f(p2^a2) * ...
int sieve_compute(const vec_int *sieve_table, int32_t x, int32_t *value) {
    if (!sieve_table || !value || x <= 0 || x >= sieve_table->size) {
        return 1;
    }

    if (x == 1) {
        *value = 1;
        return 0;
    }

    vec_int *divs = NULL;
    if (factorize(x, &divs) != 0) {
        return 2;
    }

    int64_t result = 1;
    int32_t divs_count = vec_int_get_size(divs);
    for (int32_t i = 0; i < divs_count; ++i) {
        int32_t div = 0;
        if (vec_int_get(divs, i, &div) != 0) {
            vec_int_destroy(divs);
            return 3;
        }
        int32_t div_value = 0;
        if (vec_int_get(sieve_table, div, &div_value) != 0) {
            vec_int_destroy(divs);
            return 4;
        }
        result *= div_value;
    }

    *value = (int32_t)result;
    vec_int_destroy(divs);
    return 0;
}

// Линейное решето (SPF — Smallest Prime Factor) за O(N)
int sieve_spf(uint32_t n, int32_t **min_prime, vec_int **primes) {
    if (!min_prime) {
        return 1;
    }

    *min_prime = (int32_t *)calloc(n + 1, sizeof(int32_t));
    if (!*min_prime) {
        return 2;
    }

    vec_int *pr = vec_int_init(0, 0);
    if (!pr) {
        free(*min_prime);
        *min_prime = NULL;
        return 3;
    }

    for (int32_t i = 2; i <= (int32_t)n; ++i) {
        if ((*min_prime)[i] == 0) {
            (*min_prime)[i] = i;
            vec_int_push(pr, i);
        }
        int32_t pr_size = vec_int_get_size(pr);
        for (int32_t j = 0; j < pr_size; ++j) {
            int32_t p = pr->ptr[j];
            if (p > (*min_prime)[i] || (int64_t)p * i > (int64_t)n) {
                break;
            }
            (*min_prime)[p * i] = p;
        }
    }

    if (primes) {
        *primes = pr;
    } else {
        vec_int_destroy(pr);
    }
    return 0;
}

// Быстрое вычисление значения любой мультипликативной функции f(x) за O(log x) через массив SPF
int compute_via_spf(const int32_t *min_prime, int32_t x, mult_func_t f, int32_t *value) {
    if (!min_prime || !value || x <= 0) {
        return 1;
    }
    if (x == 1) {
        *value = 1;
        return 0;
    }

    int64_t result = 1;
    while (x > 1) {
        int32_t p = min_prime[x];
        int32_t k = 0;
        while (x % p == 0) {
            x /= p;
            k++;
        }
        result *= f(p, k);
    }

    *value = (int32_t)result;
    return 0;
}
