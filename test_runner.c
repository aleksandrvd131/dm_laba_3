#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <assert.h>
#include "solution.h"
#include "functions.h"
#include "vec_int.h"

#define PI 3.14159265358979323846

static void test_vector(void) {
    printf("[TEST] Testing vec_int...\n");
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
    printf("  -> vec_int OK\n");
}

static void test_zeta(void) {
    printf("[TEST] Testing Riemann Zeta function (Task 48)...\n");

    // Тест для s = 2: zeta(2) = pi^2 / 6
    double s2 = 2.0;
    double eps4 = 1e-4;
    double expected2 = (PI * PI) / 6.0;

    double z_def2 = dzeta_def(s2, eps4);
    assert(fabs(z_def2 - expected2) <= eps4);
    printf("  zeta(2) def:   %.10lf (ожидалось: %.10lf, разница: %.2e) -> OK\n",
           z_def2, expected2, fabs(z_def2 - expected2));

    double z_euler2 = dzeta_Euler(s2, NULL, eps4);
    assert(fabs(z_euler2 - expected2) <= eps4);
    printf("  zeta(2) euler: %.10lf (ожидалось: %.10lf, разница: %.2e) -> OK\n",
           z_euler2, expected2, fabs(z_euler2 - expected2));

    // Тест для s = 4: zeta(4) = pi^4 / 90
    double s4 = 4.0;
    double eps5 = 1e-5;
    double expected4 = pow(PI, 4.0) / 90.0;

    double z_def4 = dzeta_def(s4, eps5);
    assert(fabs(z_def4 - expected4) <= eps5);
    printf("  zeta(4) def:   %.10lf (ожидалось: %.10lf, разница: %.2e) -> OK\n",
           z_def4, expected4, fabs(z_def4 - expected4));

    double z_euler4 = dzeta_Euler(s4, NULL, eps5);
    assert(fabs(z_euler4 - expected4) <= eps5);
    printf("  zeta(4) euler: %.10lf (ожидалось: %.10lf, разница: %.2e) -> OK\n",
           z_euler4, expected4, fabs(z_euler4 - expected4));
}

static void check_sieve_val(int32_t x, int32_t exp_phi, int32_t exp_mu, int32_t exp_d) {
    int32_t size = (x < 2) ? 2 : x;
    int32_t res = 0;
    vec_int *table = NULL;

    // Euler
    assert(sieve((uint32_t)size, &table, Euler) == 0);
    assert(sieve_compute(table, x, &res) == 0);
    assert(res == exp_phi);
    vec_int_destroy(table);

    // Moebius
    assert(sieve((uint32_t)size, &table, Moebius) == 0);
    assert(sieve_compute(table, x, &res) == 0);
    assert(res == exp_mu);
    vec_int_destroy(table);

    // Divisors
    assert(sieve((uint32_t)size, &table, divisors_cnt) == 0);
    assert(sieve_compute(table, x, &res) == 0);
    assert(res == exp_d);
    vec_int_destroy(table);
}

static void test_sieve(void) {
    printf("[TEST] Testing Modified Sieve (Task 49)...\n");

    // x = 1
    check_sieve_val(1, 1, 1, 1);
    printf("  x = 1:  phi=1, mu=1, d=1 -> OK\n");

    // x = 2 (простое)
    check_sieve_val(2, 1, -1, 2);
    printf("  x = 2:  phi=1, mu=-1, d=2 -> OK\n");

    // x = 3 (простое)
    check_sieve_val(3, 2, -1, 2);
    printf("  x = 3:  phi=2, mu=-1, d=2 -> OK\n");

    // x = 4 (баг в RegMain выдавал phi=12!)
    check_sieve_val(4, 2, 0, 3);
    printf("  x = 4:  phi=2, mu=0, d=3 -> OK (исправлен баг RegMain!)\n");

    // x = 6 (произведение различных простых: 2 * 3)
    check_sieve_val(6, 2, 1, 4);
    printf("  x = 6:  phi=2, mu=1, d=4 -> OK\n");

    // x = 12 (2^2 * 3)
    check_sieve_val(12, 4, 0, 6);
    printf("  x = 12: phi=4, mu=0, d=6 -> OK\n");

    // x = 30 (2 * 3 * 5)
    check_sieve_val(30, 8, -1, 8);
    printf("  x = 30: phi=8, mu=-1, d=8 -> OK\n");

    // x = 100 (2^2 * 5^2)
    check_sieve_val(100, 40, 0, 9);
    printf("  x = 100: phi=40, mu=0, d=9 -> OK\n");

    // x = 10^7 (2^7 * 5^7)
    check_sieve_val(10000000, 4000000, 0, 64);
    printf("  x = 10000000: phi=4000000, mu=0, d=64 -> OK\n");
}

static void test_spf_linear(void) {
    printf("[TEST] Testing SPF linear sieve for 10^7 elements...\n");
    int32_t *min_prime = NULL;
    vec_int *primes = NULL;
    assert(sieve_spf(10000000, &min_prime, &primes) == 0);
    assert(min_prime != NULL);
    assert(primes != NULL);
    printf("  Generated %d primes up to 10^7 in linear time!\n", vec_int_get_size(primes));

    // Проверим значения
    int32_t val = 0;
    assert(compute_via_spf(min_prime, 4, Euler, &val) == 0 && val == 2);
    assert(compute_via_spf(min_prime, 4, Moebius, &val) == 0 && val == 0);
    assert(compute_via_spf(min_prime, 4, divisors_cnt, &val) == 0 && val == 3);

    assert(compute_via_spf(min_prime, 10000000, Euler, &val) == 0 && val == 4000000);
    assert(compute_via_spf(min_prime, 10000000, Moebius, &val) == 0 && val == 0);
    assert(compute_via_spf(min_prime, 10000000, divisors_cnt, &val) == 0 && val == 64);

    free(min_prime);
    vec_int_destroy(primes);
    printf("  -> SPF linear sieve OK\n");
}

int main(void) {
    printf("================ RUNNING ALL TESTS ================\n");
    test_vector();
    test_zeta();
    test_sieve();
    test_spf_linear();
    printf("================ ALL TESTS PASSED! ================\n");
    return 0;
}
