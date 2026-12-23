#include <stdio.h>
#include <string.h>
#include "crossover.h"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

static int same_board(const Individual *a, const Individual *b)
{
    return memcmp(a->board, b->board, (size_t)a->n * sizeof(int)) == 0;
}

int test_crossover(void)
{
    int failures = 0;

    /* Elle cozulmus ornek: N = 8, aralik 2..4 */
    const int keep[8]     = {0, 1, 2, 3, 4, 5, 6, 7};
    const int fill[8]     = {3, 7, 5, 1, 6, 0, 2, 4};
    const int expected[8] = {1, 6, 2, 3, 4, 0, 7, 5};
    int child[8];
    bool used[8];
    ox_build_child(keep, fill, child, 8, 2, 4, used);
    failures += check(memcmp(child, expected, sizeof child) == 0,
                      "B-OX-01: worked example");

    /* Aralik tum diziyse cocuk birinci ebeveynin aynisi olmali */
    ox_build_child(keep, fill, child, 8, 0, 7, used);
    failures += check(memcmp(child, keep, sizeof child) == 0,
                      "B-OX-02: full segment");

    Rng rng;
    rng_seed(&rng, 42);
    int valid = 1, reset = 1, copied = 1, independent = 1;
    for (int n = 1; n <= 32; n++) {
        Individual p1 = {0}, p2 = {0}, o1 = {0}, o2 = {0}, c1 = {0}, c2 = {0};
        if (!individual_init(&p1, n) || !individual_init(&p2, n) ||
            !individual_init(&o1, n) || !individual_init(&o2, n) ||
            !individual_init(&c1, n) || !individual_init(&c2, n)) {
            failures += check(0, "B-OX: allocation");
        } else {
            for (int t = 0; t < 200; t++) {
                individual_shuffle(&p1, &rng);
                individual_shuffle(&p2, &rng);
                p1.conflicts = 5;
                p2.conflicts = 6;
                individual_copy(&o1, &p1);
                individual_copy(&o2, &p2);

                /* Olasilik 1: her zaman crossover */
                valid = valid && crossover_ox(&p1, &p2, &c1, &c2, 1.0, &rng) &&
                        individual_is_permutation(&c1) &&
                        individual_is_permutation(&c2);
                reset = reset && c1.conflicts == NOT_EVALUATED &&
                        c2.conflicts == NOT_EVALUATED;

                /* Olasilik 0: cocuklar ebeveynlerin kopyasi */
                copied = copied && crossover_ox(&p1, &p2, &c1, &c2, 0.0, &rng) &&
                         same_board(&c1, &p1) && same_board(&c2, &p2) &&
                         c1.conflicts == 5 && c2.conflicts == 6;

                /* Cocugu bozmak ebeveyni degistirmemeli */
                c1.board[0] = -1;
                c2.board[0] = -1;
                independent = independent && same_board(&p1, &o1) &&
                              same_board(&p2, &o2);
            }
        }
        individual_free(&p1);
        individual_free(&p2);
        individual_free(&o1);
        individual_free(&o2);
        individual_free(&c1);
        individual_free(&c2);
    }
    failures += check(valid, "B-OX-03: children are permutations");
    failures += check(reset, "B-OX-04: conflicts reset after crossover");
    failures += check(copied, "B-OX-05: probability zero copies parents");
    failures += check(independent, "B-OX-06: parents stay unchanged");

    return failures;
}
