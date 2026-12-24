#include <stdio.h>
#include "fitness.h"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

int test_fitness(void)
{
    int failures = 0;
    const int solved[] = {1, 3, 0, 2};
    const int identity[] = {0, 1, 2, 3};
    const int reverse[] = {3, 2, 1, 0};
    const int partial[] = {0, 2, 3, 1};
    const int one[] = {0};
    int large[32];
    for (int i = 0; i < 32; ++i) {
        large[i] = i;
    }

    failures += check(fitness_conflicts(solved, 4) == 0, "A-FIT-01: known solution");
    failures += check(fitness_conflicts(identity, 4) == 6 &&
                      fitness_conflicts(reverse, 4) == 6,
                      "A-FIT-02: both diagonal directions");
    failures += check(fitness_conflicts(partial, 4) == 1, "A-FIT-03: one conflict");
    failures += check(fitness_conflicts(one, 1) == 0, "A-FIT-04: N=1");
    failures += check(fitness_conflicts(large, 32) == 496, "A-FIT-05: 32 diagonal queens");
    failures += check(fitness_conflicts(NULL, 4) == NOT_EVALUATED &&
                      fitness_conflicts(one, 0) == NOT_EVALUATED,
                      "A-FIT-06: invalid arguments");

    Individual ind = {0};
    if (!individual_init(&ind, 4)) {
        failures += check(0, "A-FIT-07: allocation");
        return failures;
    }
    long evaluations = 0;
    fitness_evaluate(&ind, &evaluations);
    int first = ind.conflicts == 6 && evaluations == 1;
    for (int i = 0; i < 4; ++i) {
        ind.board[i] = solved[i];
    }
    fitness_evaluate(&ind, &evaluations);
    failures += check(first && ind.conflicts == 0 && evaluations == 2,
                      "A-FIT-07: evaluation count and cached conflicts");
    individual_free(&ind);
    return failures;
}
