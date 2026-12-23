#include <stdio.h>
#include <string.h>
#include "individual.h"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

int test_individual(void)
{
    int failures = 0;
    Individual a = {0}, b = {0}, single = {0}, invalid = {0};
    int allocated = individual_init(&a, 32) && individual_init(&b, 32)
                    && individual_init(&single, 1);
    if (!allocated) {
        failures += check(0, "A-IND-01: allocation");
        goto cleanup;
    }
    int initialized = a.n == 32 && a.conflicts == NOT_EVALUATED;
    for (int i = 0; i < a.n; ++i) {
        initialized = initialized && a.board[i] == i;
    }
    failures += check(initialized && individual_is_permutation(&a),
                      "A-IND-01: identity initialization");

    Rng rng, other;
    rng_seed(&rng, 42);
    int valid = 1;
    for (int i = 0; i < 1000; ++i) {
        a.conflicts = 5;
        individual_shuffle(&a, &rng);
        if (!individual_is_permutation(&a) || a.conflicts != NOT_EVALUATED) {
            valid = 0;
        }
    }
    failures += check(valid, "A-IND-02: 1000 valid shuffles");

    rng_seed(&rng, 42);
    rng_seed(&other, 42);
    individual_shuffle(&a, &rng);
    individual_shuffle(&b, &other);
    failures += check(memcmp(a.board, b.board, 32 * sizeof(int)) == 0,
                      "A-IND-03: reproducible shuffle");

    a.conflicts = 3;
    int copied = individual_copy(&b, &a);
    int old = a.board[0];
    int equal = copied && b.board != a.board &&
                b.conflicts == a.conflicts &&
                memcmp(a.board, b.board, 32 * sizeof(int)) == 0;
    b.board[0] = (old + 1) % 32;
    failures += check(equal && a.board[0] == old && individual_copy(&a, &a),
                      "A-IND-04: deep and self copy");

    individual_shuffle(&single, &rng);
    failures += check(single.board[0] == 0 && individual_is_permutation(&single)
                      && single.conflicts == NOT_EVALUATED, "A-IND-05: N=1");

    int old_row = a.board[0];
    a.board[0] = a.board[1];
    int rejected = !individual_is_permutation(&a);
    a.board[0] = 32;
    rejected = rejected && !individual_is_permutation(&a);
    a.board[0] = -1;
    rejected = rejected && !individual_is_permutation(&a);
    a.board[0] = old_row;
    failures += check(rejected && individual_is_permutation(&a),
                      "A-IND-06: invalid permutations");

    int invalid_init = !individual_init(&invalid, 0) && invalid.board == NULL
                       && !individual_init(&invalid, -1) && invalid.board == NULL;
    failures += check(invalid_init && !individual_copy(&single, &a),
                      "A-IND-07: invalid size and copy mismatch");

    individual_free(&b);
    individual_free(&b);
    failures += check(b.board == NULL && b.n == 0 && b.conflicts == NOT_EVALUATED
                      && !individual_is_permutation(&b), "A-IND-08: free and reset");

cleanup:
    individual_free(&a);
    individual_free(&b);
    individual_free(&single);
    individual_free(&invalid);
    return failures;
}
