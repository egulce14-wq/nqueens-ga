#include <stdio.h>
#include <string.h>
#include "replacement.h"

#define MAX_SIZE 12
#define BOARD_N 8

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

static int same(const Individual *a, const Individual *b)
{
    return a->conflicts == b->conflicts &&
           memcmp(a->board, b->board, (size_t)a->n * sizeof(int)) == 0;
}

int test_replacement(void)
{
    int failures = 0;
    Rng rng;
    rng_seed(&rng, 11);

    failures += check(replacement_elite_valid(10, 0) &&
                      replacement_elite_valid(10, 9) &&
                      !replacement_elite_valid(10, 10) &&
                      !replacement_elite_valid(10, -1),
                      "B-REP-01: elite count limits");
    failures += check(replacement_parent_count(10, 2) == 8 &&
                      replacement_parent_count(11, 2) == 10 &&
                      replacement_parent_count(3, 2) == 2,
                      "B-REP-02: parent count is even");

    int elites_kept = 1, all_valid = 1, parents_safe = 1, copies = 1;
    int separate = 1, allocated = 1;
    /* Cift ve tek populasyon boyutlari ile tum elit sayilari */
    for (int size = 1; size <= MAX_SIZE; size++) {
        for (int elites = 0; elites < size; elites++) {
            Population cur = {0}, before = {0}, next = {0};
            if (!population_init(&cur, size, BOARD_N) ||
                !population_init(&before, size, BOARD_N) ||
                !population_init(&next, size, BOARD_N)) {
                allocated = 0;
            } else {
                int order[MAX_SIZE], parents[MAX_SIZE + 1];
                population_randomize(&cur, &rng);
                for (int i = 0; i < size; i++) {
                    /* En iyi birey sonda olsun ki siralama gercekten kullanilsin */
                    cur.members[i].conflicts = size - i;
                    order[i] = size - 1 - i;
                    individual_copy(&before.members[i], &cur.members[i]);
                }
                int needed = replacement_parent_count(size, elites);
                for (int i = 0; i < needed; i++)
                    parents[i] = rng_int(&rng, size);

                GAConfig cfg = {0};
                cfg.elite_count = elites;
                cfg.crossover_prob = 1.0;
                cfg.mutation = MUTATE_SWAP;
                cfg.mutation_prob = 1.0;
                if (!replacement_next_generation(&cur, &next, order, parents,
                                                 &cfg, &rng))
                    all_valid = 0;
                for (int i = 0; i < size; i++) {
                    if (i < elites && !same(&next.members[i], &cur.members[order[i]]))
                        elites_kept = 0;
                    if (i >= elites && next.members[i].conflicts != NOT_EVALUATED)
                        all_valid = 0;
                    if (!individual_is_permutation(&next.members[i]))
                        all_valid = 0;
                    if (!same(&cur.members[i], &before.members[i]))
                        parents_safe = 0;
                    if (next.members[i].board == cur.members[i].board)
                        separate = 0;
                }

                /* Crossover ve mutasyon kapaliyken cocuklar ebeveynin kopyasi */
                cfg.crossover_prob = 0.0;
                cfg.mutation_prob = 0.0;
                if (!replacement_next_generation(&cur, &next, order, parents,
                                                 &cfg, &rng))
                    copies = 0;
                for (int i = elites; i < size; i++)
                    if (!same(&next.members[i], &cur.members[parents[i - elites]]))
                        copies = 0;
            }
            population_free(&cur);
            population_free(&before);
            population_free(&next);
        }
    }
    failures += check(allocated && elites_kept, "B-REP-03: best individuals kept");
    failures += check(allocated && all_valid, "B-REP-04: odd and even sizes filled");
    failures += check(allocated && parents_safe && separate,
                      "B-REP-05: current generation unchanged");
    failures += check(allocated && copies, "B-REP-06: zero probabilities copy parents");

    Population a = {0}, b = {0};
    int rejected = 0;
    if (population_init(&a, 4, BOARD_N) && population_init(&b, 5, BOARD_N)) {
        const int idx[6] = {0, 1, 2, 3, 0, 1};
        GAConfig cfg = {0};
        rejected = !replacement_next_generation(&a, &a, idx, idx, &cfg, &rng) &&
                   !replacement_next_generation(&a, &b, idx, idx, &cfg, &rng);
        cfg.elite_count = 4;
        Population c = {0};
        rejected = rejected && population_init(&c, 4, BOARD_N) &&
                   !replacement_next_generation(&a, &c, idx, idx, &cfg, &rng);
        population_free(&c);
    }
    failures += check(rejected, "B-REP-07: invalid parameters rejected");
    population_free(&a);
    population_free(&b);
    return failures;
}
