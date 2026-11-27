#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "solution.h"
#include "functions.h"

// Печать справки по теоретическим значениям для самопроверки
static void print_theoretical_zeta(double s) {
    if (fabs(s - 2.0) < 1e-7) {
        printf("  [Теория: zeta(2) = pi^2 / 6 ≈ 1.6449340668482264]\n");
    } else if (fabs(s - 3.0) < 1e-7) {
        printf("  [Теория: zeta(3) = константа Апери ≈ 1.2020569031595943]\n");
    } else if (fabs(s - 4.0) < 1e-7) {
        printf("  [Теория: zeta(4) = pi^4 / 90 ≈ 1.0823232337111382]\n");
    }
}

int main(void) {
    int opcode = 0;
    printf("Input number of task (48 or 49): ");
    if (scanf("%d", &opcode) != 1) {
        printf("Invalid input!\n");
        return 1;
    }

    if (opcode == 48) {
        double s = 0.0, eps = 0.0;
        printf("Input s and eps: ");
        if (scanf("%lf %lf", &s, &eps) != 2) {
            printf("Error reading s and eps!\n");
            return 1;
        }

        if (s <= 1.0) {
            printf("Error: s must be > 1.0 (s in R > 1)!\n");
            return 1;
        }
        if (eps <= 0.0) {
            printf("Error: eps must be > 0!\n");
            return 1;
        }

        // Вычисление через ряд по определению
        double val_def = dzeta_def(s, eps);
        printf("\nDzeta(s) via definition: %.16lf\n", val_def);

        // Расчет границы простых чисел для произведения Эйлера
        // Ошибка хвоста произведения ограничена: R <= 1 / ((s - 1) * M^(s - 1)) <= eps
        double power = 1.0 / (s - 1.0);
        double target = 1.0 / (eps * (s - 1.0));
        double bound = ceil(pow(target, power));
        if (bound > 10000000.0) {
            bound = 10000000.0; // безопасный порог по памяти (10^7)
        }
        if (bound < 2.0) {
            bound = 2.0;
        }

        vec_int *primes = Eratosphene((int32_t)bound);
        if (!primes) {
            printf("Error: memory allocation failed for primes!\n");
            return 1;
        }

        double val_euler = dzeta_Euler(s, primes, eps);
        printf("Dzeta(s) via Euler's multiplication: %.16lf\n", val_euler);
        print_theoretical_zeta(s);

        vec_int_destroy(primes);
        return 0;

    } else if (opcode == 49) {
        int32_t x = 0;
        int32_t result = 0;
        const int32_t MAX_LIMIT = 10000000;

        printf("Input natural x: ");
        if (scanf("%d", &x) != 1 || x <= 0) {
            printf("Error: natural number x > 0 required!\n");
            return 1;
        }

        if (x > MAX_LIMIT) {
            printf("Error: x must be <= %d according to task condition!\n", MAX_LIMIT);
            return 1;
        }

        // Для вычисления значений для конкретного x таблица решета
        // строится до x (или до 10^7 при необходимости).
        // Достаточно размера max(x, 2), так как все простые делители x <= x.
        int32_t sieve_size = (x < 2) ? 2 : x;
        vec_int *sieve_res = NULL;

        // 1. Функция Эйлера phi(x)
        printf("Euler(x): ");
        if (sieve((uint32_t)sieve_size, &sieve_res, Euler) != 0 ||
            sieve_compute(sieve_res, x, &result) != 0) {
            printf("Error!\n");
        } else {
            printf("%d\n", result);
        }
        vec_int_destroy(sieve_res);
        sieve_res = NULL;

        // 2. Функция Мёбиуса mu(x)
        printf("Moebius(x): ");
        if (sieve((uint32_t)sieve_size, &sieve_res, Moebius) != 0 ||
            sieve_compute(sieve_res, x, &result) != 0) {
            printf("Error!\n");
        } else {
            printf("%d\n", result);
        }
        vec_int_destroy(sieve_res);
        sieve_res = NULL;

        // 3. Число делителей d(x)
        printf("Count of divisors: ");
        if (sieve((uint32_t)sieve_size, &sieve_res, divisors_cnt) != 0 ||
            sieve_compute(sieve_res, x, &result) != 0) {
            printf("Error!\n");
        } else {
            printf("%d\n", result);
        }
        vec_int_destroy(sieve_res);
        sieve_res = NULL;

        return 0;
    } else {
        printf("Unknown task opcode: %d. Please choose 48 or 49.\n", opcode);
        return 1;
    }
}
