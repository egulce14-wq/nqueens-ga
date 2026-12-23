#include <stdio.h>
#include <string.h>
#include "mutation.h"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

/* Iki dizinin farkli oldugu ilk ve son indeksi bulur, fark sayisini doner. */
static int differences(const Individual *a, const Individual *b,
                       int *first, int *last)
{
    int count = 0;
    *first = -1;
    *last = -1;
    for (int i = 0; i < a->n; i++) {
        if (a->board[i] != b->board[i]) {
            if (*first < 0)
                *first = i;
            *last = i;
            count++;
        }
    }
    return count;
}

int test_mutation(void)
{
    int failures = 0;
    Individual a = {0}, old = {0}, single = {0};
    if (!individual_init(&a, 16) || !individual_init(&old, 16) ||
        !individual_init(&single, 1)) {
        failures += check(0, "B-MUT: allocation");
        goto cleanup;
    }

    Rng rng;
    rng_seed(&rng, 7);
    int first, last;
    int unchanged = 1, swapped = 1, inverted = 1, valid = 1, reset = 1;
    for (int t = 0; t < 1000; t++) {
        individual_shuffle(&a, &rng);
        a.conflicts = 3;
        individual_copy(&old, &a);

        /* Olasilik 0: hicbir sey degismemeli */
        if (mutation_apply(&a, MUTATE_SWAP, 0.0, &rng) ||
            mutation_apply(&a, MUTATE_INVERSION, 0.0, &rng) ||
            differences(&a, &old, &first, &last) != 0 || a.conflicts != 3)
            unchanged = 0;

        /* Swap: tam iki sutun degismeli */
        if (!mutation_apply(&a, MUTATE_SWAP, 1.0, &rng) ||
            differences(&a, &old, &first, &last) != 2)
            swapped = 0;
        valid = valid && individual_is_permutation(&a);
        reset = reset && a.conflicts == NOT_EVALUATED;

        /* Inversion: degisen aralik eskisinin tersi olmali */
        individual_copy(&a, &old);
        if (!mutation_apply(&a, MUTATE_INVERSION, 1.0, &rng) ||
            differences(&a, &old, &first, &last) < 2) {
            inverted = 0;
        } else {
            for (int i = first; i <= last; i++)
                if (a.board[i] != old.board[first + last - i])
                    inverted = 0;
        }
        valid = valid && individual_is_permutation(&a);
        reset = reset && a.conflicts == NOT_EVALUATED;
    }
    failures += check(unchanged, "B-MUT-01: probability zero");
    failures += check(swapped, "B-MUT-02: swap changes two columns");
    failures += check(inverted, "B-MUT-03: inversion reverses a segment");
    failures += check(valid, "B-MUT-04: permutations preserved");
    failures += check(reset, "B-MUT-05: conflicts reset after mutation");

    /* Olasilik yavru basinadir: 0.10 yaklasik %10 vermeli */
    int hits = 0;
    for (int t = 0; t < 10000; t++)
        hits += mutation_apply(&a, MUTATE_SWAP, 0.10, &rng);
    failures += check(hits > 850 && hits < 1150, "B-MUT-06: rate per offspring");

    failures += check(!mutation_apply(&single, MUTATE_SWAP, 1.0, &rng) &&
                      !mutation_apply(&single, MUTATE_INVERSION, 1.0, &rng) &&
                      single.board[0] == 0, "B-MUT-07: N=1 is a no-op");

cleanup:
    individual_free(&a);
    individual_free(&old);
    individual_free(&single);
    return failures;
}
