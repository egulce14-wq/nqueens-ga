#include <stdio.h>
#include <limits.h>
#include "rng.h"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

int test_rng(void)
{
    int failures = 0;
    Rng a, b;

    rng_seed(&a, 0);
    rng_seed(&b, 0);
    int reproducible = 1;
    for (int i = 0; i < 1000; ++i) {
        if (rng_int(&a, 1000) != rng_int(&b, 1000)) {
            reproducible = 0;
        }
        if (rng_double(&a) != rng_double(&b)) {
            reproducible = 0;
        }
    }
    failures += check(reproducible, "A-RNG-01: same seed");

    rng_seed(&a, 42);
    int in_range = 1;
    const int bounds[] = {2, 3, 32, INT_MAX};
    for (unsigned int j = 0; j < sizeof bounds / sizeof bounds[0]; ++j) {
        for (int i = 0; i < 1000; ++i) {
            int value = rng_int(&a, bounds[j]);
            if (value < 0 || value >= bounds[j]) {
                in_range = 0;
            }
        }
    }
    failures += check(in_range, "A-RNG-02: integer range");

    rng_seed(&a, 123);
    int unit_bound = 1;
    for (int i = 0; i < 1000; ++i) {
        if (rng_int(&a, 1) != 0) {
            unit_bound = 0;
        }
    }
    failures += check(unit_bound, "A-RNG-03: bound one");

    rng_seed(&a, 42);
    int double_range = 1;
    for (int i = 0; i < 10000; ++i) {
        double value = rng_double(&a);
        if (!(value >= 0.0 && value < 1.0)) {
            double_range = 0;
        }
    }
    failures += check(double_range, "A-RNG-04: double range");

    rng_seed(&a, 0);
    int first = rng_int(&a, INT_MAX);
    int varied = 0;
    for (int i = 0; i < 20; ++i) {
        if (rng_int(&a, INT_MAX) != first) {
            varied = 1;
        }
    }
    failures += check(varied, "A-RNG-05: zero seed advances");

    rng_seed(&a, 42);
    rng_seed(&b, 43);
    int different = 0;
    for (int i = 0; i < 100; ++i) {
        if (rng_int(&a, 1000) != rng_int(&b, 1000)) {
            different = 1;
        }
    }
    failures += check(different, "A-RNG-06: different seeds");

    return failures;
}
