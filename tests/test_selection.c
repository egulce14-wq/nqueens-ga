#include <stdio.h>
#include <string.h>
#include "selection.h"

enum { SIZE = 5, DRAWS = 20000 };

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

/* Beklenen sayi +-300 icinde mi? 20000 cekiliste sapma yaklasik 70'tir. */
static int near(int count, int expected)
{
    return count > expected - 300 && count < expected + 300;
}

static void count_tournament(const Population *pop, int tournament_size,
                             int counts[SIZE])
{
    Rng rng;
    rng_seed(&rng, 21);
    memset(counts, 0, SIZE * sizeof counts[0]);
    for (int i = 0; i < DRAWS; i++)
        counts[selection_tournament(pop, tournament_size, &rng)]++;
}

int test_selection(void)
{
    int failures = 0, counts[SIZE], order[SIZE];
    const int conflicts[SIZE] = {3, 0, 6, 1, 3};
    const int expected[SIZE] = {1, 3, 0, 4, 2};
    Population pop = {0}, before = {0};
    Rng rng, same;
    if (!population_init(&pop, SIZE, 4) || !population_init(&before, SIZE, 4)) {
        failures += check(0, "A-SEL: allocation");
        goto cleanup;
    }
    rng_seed(&rng, 5);
    population_randomize(&pop, &rng);
    for (int i = 0; i < SIZE; i++) {
        pop.members[i].conflicts = conflicts[i];
        individual_copy(&before.members[i], &pop.members[i]);
    }

    selection_rank_order(&pop, order);
    failures += check(memcmp(order, expected, sizeof order) == 0,
                      "A-SEL-01: best to worst, ties by index");

    count_tournament(&pop, 1, counts);
    int uniform = 1;
    for (int i = 0; i < SIZE; i++)
        uniform = uniform && near(counts[i], DRAWS / SIZE);
    failures += check(uniform, "A-SEL-02: tournament of one is a random choice");

    /* 3 adayda en iyinin kazanma olasiligi 1 - (4/5)^3 = 0.488,
       en kotununki (1/5)^3 = 0.008 */
    count_tournament(&pop, 3, counts);
    failures += check(near(counts[1], 9760) && near(counts[2], 160) &&
                      counts[2] > 0,
                      "A-SEL-03: tournament favours fewer conflicts");

    count_tournament(&pop, 200, counts);
    failures += check(counts[1] == DRAWS,
                      "A-SEL-04: very large tournament picks the best");

    /* Biletler 5, 4, 3, 2, 1: toplam 15 */
    rng_seed(&rng, 22);
    memset(counts, 0, sizeof counts);
    for (int i = 0; i < DRAWS; i++)
        counts[selection_rank(order, SIZE, &rng)]++;
    int by_rank = 1;
    for (int i = 0; i < SIZE; i++)
        by_rank = by_rank && near(counts[order[i]], DRAWS * (SIZE - i) / 15);
    failures += check(by_rank, "A-SEL-05: probability follows the rank");

    rng_seed(&rng, 9);
    rng_seed(&same, 9);
    int equal = 1;
    for (int i = 0; i < 1000; i++)
        equal = equal &&
                selection_tournament(&pop, 3, &rng) ==
                    selection_tournament(&pop, 3, &same) &&
                selection_rank(order, SIZE, &rng) ==
                    selection_rank(order, SIZE, &same);
    failures += check(equal, "A-SEL-06: same seed gives the same choices");

    int unchanged = 1;
    for (int i = 0; i < SIZE; i++)
        unchanged = unchanged &&
                    pop.members[i].conflicts == before.members[i].conflicts &&
                    memcmp(pop.members[i].board, before.members[i].board,
                           4 * sizeof(int)) == 0;
    failures += check(unchanged, "A-SEL-07: population is not changed");

    /* Tek bireylik populasyon: pop'un ilk bireyini gosterir, free edilmez */
    Population single = {.size = 1, .members = pop.members};
    int only[1] = {-1};
    selection_rank_order(&single, only);
    failures += check(only[0] == 0 && selection_tournament(&single, 3, &rng) == 0 &&
                      selection_rank(only, 1, &rng) == 0,
                      "A-SEL-08: population of one");

cleanup:
    population_free(&pop);
    population_free(&before);
    return failures;
}
