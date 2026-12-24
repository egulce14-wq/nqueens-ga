#include <stdio.h>
#include <string.h>
#include "fitness.h"
#include "ga.h"
#include "validator.h"

#define LOG_A "build/test_ga_a.csv"
#define LOG_B "build/test_ga_b.csv"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

static GAConfig settings(int n, long budget, uint64_t seed)
{
    GAConfig config = {
        .n = n,
        .population_size = 100,
        .max_generations = 100000,
        .max_evaluations = budget,
        .selection = SELECT_TOURNAMENT,
        .tournament_size = 3,
        .crossover_prob = 0.9,
        .mutation = MUTATE_SWAP,
        .mutation_prob = 0.1,
        .elite_count = 2,
        .seed = seed
    };
    return config;
}

/* Cozum iddiasi validator ile dogrulaniyor mu? */
static int solved_correctly(const RunResult *r, long budget)
{
    return r->solved && r->reason == STOP_SOLVED && r->best.conflicts == 0 &&
           r->evaluations >= 1 && r->evaluations <= budget &&
           validate_solution(r->best.board, r->best.n) == VALID_SOLUTION;
}

/* Basarisiz aramada tahta gecerli permutasyon, puan da dogru mu? */
static int unsolved_correctly(const RunResult *r, StopReason reason)
{
    return !r->solved && r->reason == reason && r->best.conflicts > 0 &&
           individual_is_permutation(&r->best) &&
           r->best.conflicts == fitness_conflicts(r->best.board, r->best.n);
}

static int run_with_log(const GAConfig *config, const char *path, RunResult *r)
{
    Logger log = {0};
    int ok = logger_open_generations(&log, path) &&
             ga_run(config, &log, "T", r);
    return logger_close(&log) && ok;
}

static int files_equal(const char *path_a, const char *path_b)
{
    FILE *a = fopen(path_a, "r"), *b = fopen(path_b, "r");
    int equal = a != NULL && b != NULL;
    long length = 0;
    while (equal) {
        int x = fgetc(a), y = fgetc(b);
        equal = x == y;
        if (x == EOF)
            break;
        length++;
    }
    if (a != NULL)
        fclose(a);
    if (b != NULL)
        fclose(b);
    return equal && length > 0;
}

/* Kayitta nesiller sirali mi, en iyi deger hic kotulesiyor mu? */
static int log_is_consistent(const char *path, const RunResult *r)
{
    char line[256];
    int rows = 0, last_best = 0;
    long last_evaluations = 0;
    FILE *f = fopen(path, "r");
    if (f == NULL)
        return 0;
    int ok = fgets(line, sizeof line, f) != NULL;   /* baslik */
    while (ok && fgets(line, sizeof line, f) != NULL) {
        int n, generation, best, worst;
        unsigned long long seed;
        double average;
        long evaluations;
        ok = sscanf(line, "T,%d,%llu,%d,%d,%lf,%d,%ld", &n, &seed, &generation,
                    &best, &average, &worst, &evaluations) == 7 &&
             generation == rows && best <= average && average <= worst &&
             (rows == 0 || best <= last_best) &&
             evaluations >= last_evaluations;
        last_best = best;
        last_evaluations = evaluations;
        rows++;
    }
    fclose(f);
    return ok && rows == r->generations + 1 && last_best == r->best.conflicts &&
           last_evaluations == r->evaluations;
}

static int count_rejected(void)
{
    enum { CASES = 13 };
    GAConfig bad[CASES];
    for (int i = 0; i < CASES; i++)
        bad[i] = settings(8, 1000, 1);
    bad[0].n = 0;
    bad[1].n = -4;
    bad[2].n = GA_MAX_BOARD_SIZE + 1;
    bad[3].population_size = 1;
    bad[4].max_generations = 0;
    bad[5].max_evaluations = 0;
    bad[6].tournament_size = 0;
    bad[7].tournament_size = 101;
    bad[8].crossover_prob = 1.5;
    bad[9].mutation_prob = -0.1;
    bad[10].elite_count = -1;
    bad[11].elite_count = 100;
    bad[12].selection = (SelectionMethod)9;

    int rejected = 0;
    for (int i = 0; i < CASES; i++) {
        RunResult r;
        rejected += ga_config_error(&bad[i]) != NULL &&
                    !ga_run(&bad[i], NULL, "T", &r) && !r.solved &&
                    r.reason == STOP_ERROR && r.best.board == NULL;
        individual_free(&r.best);
    }
    return rejected == CASES;
}

int test_ga(void)
{
    int failures = 0;
    RunResult r = {0}, again = {0};
    GAConfig config;

    int ok = 1;
    for (int combination = 0; combination < 4; combination++) {
        for (uint64_t seed = 1; seed <= 5; seed++) {
            config = settings(8, 200000, seed);
            config.selection = combination < 2 ? SELECT_TOURNAMENT : SELECT_RANK;
            config.mutation = combination % 2 == 0 ? MUTATE_SWAP : MUTATE_INVERSION;
            ok = ga_run(&config, NULL, "T", &r) &&
                 solved_correctly(&r, config.max_evaluations) && ok;
            individual_free(&r.best);
        }
    }
    failures += check(ok, "B-GA-01: N=8 solved with every operator combination");

    /* 777: butce bir neslin ortasinda biter */
    config = settings(32, 777, 1);
    ok = ga_run(&config, NULL, "T", &r);
    failures += check(ok && unsolved_correctly(&r, STOP_EVALUATIONS) &&
                      r.evaluations == 777,
                      "B-GA-02: stops exactly at the evaluation budget");
    individual_free(&r.best);

    config = settings(32, 1000000, 1);
    config.max_generations = 3;
    ok = ga_run(&config, NULL, "T", &r);
    failures += check(ok && unsolved_correctly(&r, STOP_GENERATIONS) &&
                      r.generations == 3 && r.evaluations <= 100 + 3 * 98,
                      "B-GA-03: stops at the generation limit");
    individual_free(&r.best);

    config = settings(16, 5000, 99);
    ok = run_with_log(&config, LOG_A, &r) && run_with_log(&config, LOG_B, &again);
    failures += check(ok && r.solved == again.solved &&
                      r.evaluations == again.evaluations &&
                      r.generations == again.generations &&
                      memcmp(r.best.board, again.best.board,
                             16 * sizeof(int)) == 0 &&
                      files_equal(LOG_A, LOG_B),
                      "B-GA-04: same seed gives the same run and log");
    failures += check(ok && log_is_consistent(LOG_A, &r),
                      "B-GA-05: log is ordered and the best never gets worse");
    individual_free(&r.best);
    individual_free(&again.best);
    remove(LOG_A);
    remove(LOG_B);

    /* Yeni tahta uretilmiyorsa sadece ilk populasyon degerlendirilir */
    config = settings(16, 100000, 5);
    config.crossover_prob = 0.0;
    config.mutation_prob = 0.0;
    config.max_generations = 20;
    ok = ga_run(&config, NULL, "T", &r);
    failures += check(ok && unsolved_correctly(&r, STOP_GENERATIONS) &&
                      r.evaluations == 100 && r.generations == 20,
                      "B-GA-06: unchanged copies are not evaluated again");
    individual_free(&r.best);

    ok = 1;
    const int sizes[3] = {2, 3, 7};
    for (int s = 0; s < 3; s++) {
        for (int elites = 0; elites < sizes[s]; elites++) {
            config = settings(6, 500, 3);
            config.population_size = sizes[s];
            config.tournament_size = 2;
            config.elite_count = elites;
            ok = ga_run(&config, NULL, "T", &r) &&
                 (solved_correctly(&r, 500) ||
                  unsolved_correctly(&r, STOP_EVALUATIONS)) && ok;
            individual_free(&r.best);
        }
    }
    failures += check(ok, "B-GA-07: small and odd populations");

    config = settings(1, 10, 1);
    ok = ga_run(&config, NULL, "T", &r);
    failures += check(ok && solved_correctly(&r, 10) && r.evaluations == 1 &&
                      r.generations == 0, "B-GA-08: N=1 solved at once");
    individual_free(&r.best);

    ok = 1;
    for (int n = 2; n <= 3; n++) {
        config = settings(n, 500, 1);
        ok = ga_run(&config, NULL, "T", &r) &&
             unsolved_correctly(&r, STOP_EVALUATIONS) && ok;
        individual_free(&r.best);
    }
    failures += check(ok, "B-GA-09: N=2 and N=3 reported as unsolved");

    failures += check(count_rejected(), "B-GA-10: invalid settings rejected");

    /* Ayar degisince arama da degismeli, yoksa deneyler anlamsiz olur */
    int used = 1;
    for (int change = 0; change < 2; change++) {
        config = settings(16, 5000, 99);
        ok = run_with_log(&config, LOG_A, &r);
        if (change == 0)
            config.selection = SELECT_RANK;
        else
            config.mutation = MUTATE_INVERSION;
        ok = run_with_log(&config, LOG_B, &again) && ok;
        used = used && ok && !files_equal(LOG_A, LOG_B);
        individual_free(&r.best);
        individual_free(&again.best);
    }
    failures += check(used, "B-GA-11: selection and mutation settings are used");
    remove(LOG_A);
    remove(LOG_B);

    /* Acilmamis kayit dosyasi: hata gizlenmemeli */
    Logger closed = {0};
    config = settings(8, 1000, 1);
    failures += check(!ga_run(&config, &closed, "T", &r) && !r.solved &&
                      r.reason == STOP_ERROR,
                      "B-GA-12: logging failure is reported");
    individual_free(&r.best);

    return failures;
}
