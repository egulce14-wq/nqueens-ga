#include <stdio.h>
#include <string.h>
#include "logger.h"

#define LOG_PATH "build/test_log.csv"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

/* Dosyanin istenen satiri beklenenle ayni mi? (ilk satir 1) */
static int line_is(int wanted, const char *expected)
{
    char line[512];
    int found = 0, number = 0;
    FILE *f = fopen(LOG_PATH, "r");
    if (f == NULL)
        return 0;
    while (fgets(line, sizeof line, f) != NULL) {
        if (++number == wanted) {
            line[strcspn(line, "\n")] = '\0';
            found = strcmp(line, expected) == 0;
        }
    }
    fclose(f);
    return found;
}

static int count_commas(int wanted)
{
    int commas = 0, number = 1, c;
    FILE *f = fopen(LOG_PATH, "r");
    if (f == NULL)
        return -1;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n')
            number++;
        else if (c == ',' && number == wanted)
            commas++;
    }
    fclose(f);
    return commas;
}

int test_logger(void)
{
    int failures = 0;
    Logger log = {0};
    GenerationStats stats = {0};
    Population pop = {0};
    Individual best = {0};
    if (!population_init(&pop, 4, 4) || !individual_init(&best, 4)) {
        failures += check(0, "B-LOG: allocation");
        goto cleanup;
    }

    const int conflicts[4] = {3, 1, 6, 1};
    for (int i = 0; i < 4; i++)
        pop.members[i].conflicts = conflicts[i];
    failures += check(logger_compute_stats(&pop, 7, 120, &stats) &&
                      stats.generation == 7 && stats.best == 1 &&
                      stats.worst == 6 && stats.average == 2.75 &&
                      stats.evaluations == 120,
                      "B-LOG-01: best, average and worst");

    GenerationStats unused;
    pop.members[2].conflicts = NOT_EVALUATED;
    failures += check(!logger_compute_stats(&pop, 7, 120, &unused),
                      "B-LOG-02: unevaluated member rejected");

    GAConfig cfg = {0};
    cfg.n = 4;
    cfg.population_size = 50;
    cfg.max_generations = 200;
    cfg.max_evaluations = 10000;
    cfg.selection = SELECT_TOURNAMENT;
    cfg.tournament_size = 3;
    cfg.crossover_prob = 0.9;
    cfg.mutation = MUTATE_SWAP;
    cfg.mutation_prob = 0.1;
    cfg.elite_count = 2;
    cfg.seed = 18446744073709551615u;   /* en buyuk 64 bit seed */

    int ok = logger_open_generations(&log, LOG_PATH) &&
             logger_write_generation(&log, "A", &cfg, &stats);
    ok = logger_close(&log) && ok;
    failures += check(ok &&
        line_is(1, "config,n,seed,generation,best_conflicts,average_conflicts,"
                   "worst_conflicts,evaluations") &&
        line_is(2, "A,4,18446744073709551615,7,1,2.7500,6,120"),
        "B-LOG-03: generation row");

    const int solution[4] = {1, 3, 0, 2};
    memcpy(best.board, solution, sizeof solution);
    best.conflicts = 0;
    RunResult result = {0};
    result.solved = true;
    result.reason = STOP_SOLVED;
    result.best = best;
    result.generations = 7;
    result.evaluations = 120;
    result.elapsed_ms = 1.5;
    cfg.seed = 42;
    RunResult failed = result;
    failed.solved = false;
    failed.reason = STOP_EVALUATIONS;
    failed.best.conflicts = 2;
    RunResult error = {0};
    error.reason = STOP_ERROR;
    error.best.conflicts = NOT_EVALUATED;

    ok = logger_open_runs(&log, LOG_PATH) &&
         logger_write_run(&log, "A", true, &cfg, &result) &&
         logger_write_run(&log, "random", false, &cfg, &failed) &&
         logger_write_run(&log, "A", true, &cfg, &error);
    cfg.selection = SELECT_RANK;
    ok = ok && logger_write_run(&log, "B", true, &cfg, &failed);
    ok = logger_close(&log) && ok;
    failures += check(ok && line_is(2,
        "A,4,42,10000,50,200,tournament,3,0.9000,swap,0.1000,2,"
        "1,solved,0,7,120,1.500,1 3 0 2"), "B-LOG-04: successful run row");
    failures += check(ok && line_is(3,
        "random,4,42,10000,,,,,,,,,0,evaluation_limit,2,7,120,1.500,1 3 0 2"),
        "B-LOG-05: failed random-search row");
    failures += check(ok && line_is(4,
        "A,4,42,10000,50,200,tournament,3,0.9000,swap,0.1000,2,"
        "0,error,,0,0,0.000,"), "B-LOG-06: missing values stay empty");

    int columns = count_commas(1);
    int aligned = columns == 18;
    for (int i = 2; i <= 5; i++)
        aligned = aligned && count_commas(i) == columns;
    failures += check(aligned, "B-LOG-07: every row has the same columns");

    ok = logger_open_runs(&log, LOG_PATH);
    failures += check(ok && !logger_write_run(&log, "A,B", true, &cfg, &result) &&
                      !logger_write_generation(&log, "", &cfg, &stats),
                      "B-LOG-08: invalid labels rejected");
    logger_close(&log);

    failures += check(!logger_open_runs(&log, "no_such_folder/x.csv") &&
                      !logger_write_run(&log, "A", true, &cfg, &result) &&
                      logger_close(&log), "B-LOG-09: file cannot be opened");
    remove(LOG_PATH);

cleanup:
    population_free(&pop);
    individual_free(&best);
    return failures;
}
