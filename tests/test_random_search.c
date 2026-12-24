#include <stdio.h>
#include <string.h>
#include "fitness.h"
#include "random_search.h"
#include "validator.h"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

static GAConfig settings(int n, long budget, uint64_t seed)
{
    GAConfig config = {0};
    config.n = n;
    config.max_evaluations = budget;
    config.seed = seed;
    return config;
}

/* Butce bitti, cozum yok ve saklanan tahta gecerli bir permutasyon mu? */
static int stopped_at_budget(const RunResult *r, long budget)
{
    return !r->solved && r->reason == STOP_EVALUATIONS &&
           r->evaluations == budget && individual_is_permutation(&r->best) &&
           r->best.conflicts > 0 &&
           r->best.conflicts == fitness_conflicts(r->best.board, r->best.n);
}

int test_random_search(void)
{
    int failures = 0;
    RunResult r, again;

    /* N = 4: 20 farkli seed, her cozum validator'dan gecmeli */
    int solved = 1;
    for (uint64_t seed = 1; seed <= 20; seed++) {
        GAConfig config = settings(4, 2000, seed);
        solved = solved && random_search_run(&config, &r) && r.solved &&
                 r.reason == STOP_SOLVED && r.best.conflicts == 0 &&
                 r.evaluations >= 1 && r.evaluations <= 2000 &&
                 validate_solution(r.best.board, r.best.n) == VALID_SOLUTION;
        individual_free(&r.best);
    }
    failures += check(solved, "B-RS-01: N=4 solved and validated");

    GAConfig large = settings(32, 500, 7);
    int ok = random_search_run(&large, &r);
    failures += check(ok && stopped_at_budget(&r, 500),
                      "B-RS-02: stops exactly at the budget");
    individual_free(&r.best);

    /* N = 2 ve N = 3 icin cozum yok: hata degil, basarisiz arama */
    int impossible = 1;
    for (int n = 2; n <= 3; n++) {
        GAConfig config = settings(n, 100, 1);
        impossible = impossible && random_search_run(&config, &r) &&
                     stopped_at_budget(&r, 100);
        individual_free(&r.best);
    }
    failures += check(impossible, "B-RS-03: N=2 and N=3 reported as unsolved");

    GAConfig single = settings(1, 10, 1);
    ok = random_search_run(&single, &r);
    failures += check(ok && r.solved && r.evaluations == 1 &&
                      r.best.board[0] == 0, "B-RS-04: N=1 solved at once");
    individual_free(&r.best);

    GAConfig repeat = settings(16, 2000, 99);
    int first_ok = random_search_run(&repeat, &r);
    int second_ok = random_search_run(&repeat, &again);
    failures += check(first_ok && second_ok && r.solved == again.solved &&
                      r.evaluations == again.evaluations &&
                      r.best.conflicts == again.best.conflicts &&
                      memcmp(r.best.board, again.best.board,
                             16 * sizeof(int)) == 0,
                      "B-RS-05: same seed gives the same run");
    individual_free(&again.best);

    /* Ayni diziyi elle yeniden uret: en kucuk deger saklanmis olmali */
    Individual replay = {0};
    int smallest = -1;
    if (individual_init(&replay, 16)) {
        Rng rng;
        rng_seed(&rng, 99);
        for (long i = 0; first_ok && i < r.evaluations; i++) {
            individual_shuffle(&replay, &rng);
            int c = fitness_conflicts(replay.board, 16);
            if (smallest < 0 || c < smallest)
                smallest = c;
        }
    }
    failures += check(first_ok && smallest == r.best.conflicts,
                      "B-RS-06: best candidate is kept");
    individual_free(&replay);
    individual_free(&r.best);

    const GAConfig invalid[3] = {settings(0, 100, 1), settings(-1, 100, 1),
                                 settings(8, 0, 1)};
    int rejected = 1;
    for (int i = 0; i < 3; i++)
        rejected = !random_search_run(&invalid[i], &r) && !r.solved &&
                   r.reason == STOP_ERROR && r.best.board == NULL &&
                   r.best.conflicts == NOT_EVALUATED && rejected;
    failures += check(rejected, "B-RS-07: invalid settings rejected");

    return failures;
}
