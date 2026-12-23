#include <stdio.h>
#include <string.h>
#include "population.h"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

int test_population(void)
{
    int failures = 0;
    Population a = {0}, b = {0}, small = {0}, invalid = {0};
    if (!population_init(&a, 25, 16) ||
        !population_init(&b, 25, 16) ||
        !population_init(&small, 1, 1)) {
        failures += check(0, "A-POP-01: allocation");
        goto cleanup;
    }

    int valid = a.size == 25;
    for (int i = 0; i < a.size; ++i) {
        valid = valid && a.members[i].n == 16 &&
                individual_is_permutation(&a.members[i]) &&
                a.members[i].conflicts == NOT_EVALUATED;
    }
    failures += check(valid, "A-POP-01: initialization");

    int independent = 1;
    for (int i = 0; i < a.size; ++i) {
        for (int j = 0; j < i; ++j) {
            if (a.members[i].board == a.members[j].board) {
                independent = 0;
            }
        }
    }
    a.members[0].board[0] = 5;
    failures += check(independent && a.members[1].board[0] == 0,
                      "A-POP-02: independent boards");

    Rng rng, other;
    rng_seed(&rng, 77);
    rng_seed(&other, 77);
    for (int i = 0; i < a.size; ++i) {
        a.members[i].conflicts = 10;
    }
    population_randomize(&a, &rng);
    population_randomize(&b, &other);
    int randomized_valid = 1, same = 1, varied = 0;
    for (int i = 0; i < a.size; ++i) {
        randomized_valid = randomized_valid &&
            individual_is_permutation(&a.members[i]) &&
            a.members[i].conflicts == NOT_EVALUATED;
        same = same && memcmp(a.members[i].board, b.members[i].board,
                             16 * sizeof(int)) == 0;
        if (memcmp(a.members[i].board, a.members[0].board, 16 * sizeof(int)) != 0) {
            varied = 1;
        }
    }
    failures += check(randomized_valid && varied, "A-POP-03: randomize all members");
    failures += check(same, "A-POP-04: reproducible population");

    population_randomize(&small, &rng);
    failures += check(small.size == 1 && small.members[0].board[0] == 0,
                      "A-POP-05: one member and N=1");

    int rejected = !population_init(&invalid, 0, 4) &&
        !population_init(&invalid, -1, 4) &&
        !population_init(&invalid, 5, 0) &&
        !population_init(&invalid, 5, -1) &&
        invalid.members == NULL && invalid.size == 0;
    failures += check(rejected, "A-POP-06: invalid parameters");

    population_free(&a);
    population_free(&a);
    failures += check(a.size == 0 && a.members == NULL, "A-POP-07: free and reset");

cleanup:
    population_free(&a);
    population_free(&b);
    population_free(&small);
    population_free(&invalid);
    return failures;
}
