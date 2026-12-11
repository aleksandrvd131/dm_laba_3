#include "functions.h"
#include "solution.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_LIMIT 10000000

// печать справки по теоретическим значениям для самопроверки
static void print_theoretical_zeta(double s) {
    if (fabs(s - 2.0) < 1e-7) {
        printf("  теория pi^2 / 6 ~ 1.6449340668482264\n");
    } else if (fabs(s - 3.0) < 1e-7) {
        printf("  теория константа Апери ~ 1.2020569031595943\n");
    } else if (fabs(s - 4.0) < 1e-7) {
        printf("  теория pi^4 / 90 ~ 1.0823232337111382\n");
    }
}

static void print_info(void) {
    printf("лабораторная работа 3 по дискретной математике, теория чисел\n");
    printf("задание 48 — вычисление дзета-функции Римана при s > 1 с точностью eps\n");
    printf("             двумя способами — по определению и через произведение Эйлера\n");
    printf("задание 49 — вычисление функции Эйлера, функции Мёбиуса и числа делителей\n");
    printf("             для натуральных x <= 10^7 с помощью модифицированного решета\n");
    printf("формат строк в файле — 48 s eps или 49 x\n\n");
}

static int run_task(FILE *in, int interactive, int opcode, int32_t **min_prime) {
    if (opcode == 48) {
        double s = 0.0, eps = 0.0;
        if (interactive) {
            printf("введите s > 1 и точность eps > 0 ");
        }
        if (fscanf(in, "%lf %lf", &s, &eps) != 2) {
            printf("ошибка чтения s и eps!\n");
            return 1;
        }
        if (!interactive) {
            printf("задание 48, s = %g, eps = %g\n", s, eps);
        }

        if (s <= 1.0) {
            printf("ошибка, s должно быть > 1.0!\n");
            return 1;
        }
        if (eps <= 0.0) {
            printf("ошибка, eps должно быть > 0!\n");
            return 1;
        }

        double val_def = dzeta_def(s, eps);
        printf("  по определению      = %.16lf\n", val_def);

        double val_euler = dzeta_Euler(s, NULL, eps);
        if (val_euler < 0.0) {
            printf("  ошибка при вычислении через произведение Эйлера!\n");
            return 1;
        }
        printf("  произведение Эйлера = %.16lf\n", val_euler);
        print_theoretical_zeta(s);
        return 0;
    }

    if (opcode == 49) {
        int32_t x = 0;
        if (interactive) {
            printf("введите натуральное x от 1 до %d ", MAX_LIMIT);
        }
        if (fscanf(in, "%d", &x) != 1 || x <= 0) {
            printf("ошибка, нужно натуральное число x > 0!\n");
            return 1;
        }
        if (!interactive) {
            printf("задание 49, x = %d\n", x);
        }
        if (x > MAX_LIMIT) {
            printf("ошибка, x должно быть <= %d!\n", MAX_LIMIT);
            return 1;
        }

        // строим решето один раз при первом вызове задания 49
        if (*min_prime == NULL) {
            if (sieve_spf(MAX_LIMIT, min_prime, NULL) != 0) {
                printf("ошибка выделения памяти для решета!\n");
                return 1;
            }
        }

        int32_t phi = 0, mu = 0, d = 0;
        if (compute_via_spf(*min_prime, x, Euler, &phi) != 0 || compute_via_spf(*min_prime, x, Moebius, &mu) != 0 ||
            compute_via_spf(*min_prime, x, divisors_cnt, &d) != 0) {
            printf("ошибка вычисления!\n");
            return 1;
        }

        printf("  функция Эйлера  = %d\n", phi);
        printf("  функция Мёбиуса = %d\n", mu);
        printf("  число делителей = %d\n", d);
        return 0;
    }

    printf("неизвестный номер задания %d, нужно 48 или 49\n", opcode);
    return 1;
}

int main(void) {
    print_info();

    int mode = 0;
    printf("выберите режим ввода — 1 клавиатура, 2 файл ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        printf("неверный режим!\n");
        return 1;
    }

    int32_t *min_prime = NULL;
    int status = 0;

    if (mode == 1) {
        int opcode = 0;
        printf("введите номер задания — 48 или 49 ");
        if (scanf("%d", &opcode) != 1) {
            printf("ошибка ввода!\n");
            return 1;
        }
        status = run_task(stdin, 1, opcode, &min_prime);
    } else {
        char filename[256];
        printf("введите путь к файлу с входными данными ");
        if (scanf("%255s", filename) != 1) {
            printf("ошибка чтения имени файла!\n");
            return 1;
        }

        FILE *in = fopen(filename, "r");
        if (!in) {
            printf("не удалось открыть файл '%s'!\n", filename);
            return 1;
        }

        int opcode = 0;
        int count = 0;
        while (fscanf(in, "%d", &opcode) == 1) {
            count++;
            run_task(in, 0, opcode, &min_prime);
            printf("\n");
        }
        if (count == 0) {
            printf("файл пустой или неверный формат данных\n");
            status = 1;
        }
        fclose(in);
    }

    free(min_prime);
    return status;
}
