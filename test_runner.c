#include "functions.h"
#include "solution.h"
#include "vec_int.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265358979323846
// я не нашел как в си пи как константу ввести, поэтому такой костыль
static void test_vector(void) {
    printf("проверка vec_int...\n");
    vec_int *v = vec_int_init(0, 0);
    assert(v != NULL);
    assert(vec_int_get_size(v) == 0);

    for (int32_t i = 1; i <= 100; ++i) {
        assert(vec_int_push(v, i * 10) == 0);
    }
    assert(vec_int_get_size(v) == 100);

    for (int32_t i = 0; i < 100; ++i) {
        int32_t val = 0;
        assert(vec_int_get(v, i, &val) == 0);
        assert(val == (i + 1) * 10);
    }

    assert(vec_int_set(v, 42, 999) == 0);
    int32_t val42 = 0;
    assert(vec_int_get(v, 42, &val42) == 0);
    assert(val42 == 999);

    assert(vec_int_destroy(v) == 0);
    printf("  vec_int — ок\n");
}

static void test_zeta(void) {
    printf("проверка дзета-функции Римана...\n");

    // тест для s = 2, zeta(2) = pi^2 / 6 с погрешностью
    double s2 = 2.0;
    double eps4 = 1e-4;
    double expected2 = (PI * PI) / 6.0;

    double z_def2 = dzeta_def(s2, eps4);
    assert(fabs(z_def2 - expected2) <= eps4);
    printf("  s = 2, по определению %.10lf, ожидалось %.10lf, разница %.2e — ок\n", z_def2, expected2, fabs(z_def2 - expected2));

    double z_euler2 = dzeta_Euler(s2, NULL, eps4);
    assert(fabs(z_euler2 - expected2) <= eps4);
    printf("  s = 2, произведение Эйлера %.10lf, ожидалось %.10lf, разница %.2e — ок\n", z_euler2, expected2, fabs(z_euler2 - expected2));

    // тест для s = 4, zeta(4) = pi^4 / 90
    double s4 = 4.0;
    double eps5 = 1e-5;
    double expected4 = pow(PI, 4.0) / 90.0;

    double z_def4 = dzeta_def(s4, eps5);
    assert(fabs(z_def4 - expected4) <= eps5);
    printf("  s = 4, по определению %.10lf, ожидалось %.10lf, разница %.2e — ок\n", z_def4, expected4, fabs(z_def4 - expected4));

    double z_euler4 = dzeta_Euler(s4, NULL, eps5);
    assert(fabs(z_euler4 - expected4) <= eps5);
    printf("  s = 4, произведение Эйлера %.10lf, ожидалось %.10lf, разница %.2e — ок\n", z_euler4, expected4, fabs(z_euler4 - expected4));

    // Проверка на s близком к 1 (не должно быть переполнения N и возврата 1.0)
    double z_near1_def = dzeta_def(1.05, 1e-4);
    double z_near1_euler = dzeta_Euler(1.05, NULL, 1e-4);
    assert(z_near1_def > 10.0);
    assert(z_near1_euler > 10.0);
    printf("  s = 1.05, по определению %.4lf, Эйлер %.4lf — ок\n", z_near1_def, z_near1_euler);
}

static void check_spf_val(const int32_t *min_prime, int32_t x, int32_t exp_phi, int32_t exp_mu, int32_t exp_d) {
    int32_t res = 0;
    assert(compute_via_spf(min_prime, x, Euler, &res) == 0 && res == exp_phi);
    assert(compute_via_spf(min_prime, x, Moebius, &res) == 0 && res == exp_mu);
    assert(compute_via_spf(min_prime, x, divisors_cnt, &res) == 0 && res == exp_d);
    printf("  x = %d, Эйлер = %d, Мёбиус = %d, делителей = %d — ок\n", x, exp_phi, exp_mu, exp_d);
}

static void test_spf_linear(void) {
    printf("проверка линейного решета до 10^7...\n");
    int32_t *min_prime = NULL;
    vec_int *primes = NULL;
    assert(sieve_spf(10000000, &min_prime, &primes) == 0);
    assert(min_prime != NULL);
    assert(primes != NULL);
    printf("  найдено %d простых чисел до 10^7\n", vec_int_get_size(primes));

    check_spf_val(min_prime, 1, 1, 1, 1);
    check_spf_val(min_prime, 2, 1, -1, 2);
    check_spf_val(min_prime, 3, 2, -1, 2);
    check_spf_val(min_prime, 4, 2, 0, 3);
    check_spf_val(min_prime, 6, 2, 1, 4);
    check_spf_val(min_prime, 12, 4, 0, 6);
    check_spf_val(min_prime, 30, 8, -1, 8);
    check_spf_val(min_prime, 100, 40, 0, 9);
    check_spf_val(min_prime, 10000000, 4000000, 0, 64);

    free(min_prime);
    vec_int_destroy(primes);
    printf("  линейное решето — ок\n");
}

int main(void) {
    printf("запуск тестов\n");
    test_vector();
    test_zeta();
    test_spf_linear();
    printf("все тесты пройдены\n");
    return 0;
}
