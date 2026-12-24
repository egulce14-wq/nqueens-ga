#include <stdio.h>
#include <string.h>
#include "ui.h"

#define OUT_PATH "build/test_ui.txt"

static char text[8192];

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

/* Yazilan dosyayi text dizisine okur */
static int read_back(void)
{
    FILE *f = fopen(OUT_PATH, "r");
    if (f == NULL)
        return 0;
    size_t length = fread(text, 1, sizeof text - 1, f);
    text[length] = '\0';
    fclose(f);
    return 1;
}

static int print_result(bool is_ga, const GAConfig *config,
                        const RunResult *result)
{
    FILE *f = fopen(OUT_PATH, "w");
    if (f == NULL)
        return 0;
    ui_print_result(f, is_ga ? "Genetic algorithm" : "Random search", is_ga,
                    config, result);
    fclose(f);
    return read_back();
}

static int print_board(const int *board, int n)
{
    FILE *f = fopen(OUT_PATH, "w");
    if (f == NULL)
        return 0;
    ui_print_board(f, board, n);
    fclose(f);
    return read_back();
}

static int has(const char *part)
{
    return strstr(text, part) != NULL;
}

int test_ui(void)
{
    int failures = 0;
    int solution[4] = {1, 3, 0, 2};

    int ok = print_board(solution, 4);
    failures += check(ok && strcmp(text,
        "     0  1  2  3\n"
        "  0  .  .  Q  .\n"
        "  1  Q  .  .  .\n"
        "  2  .  .  .  Q\n"
        "  3  .  Q  .  .\n") == 0, "B-UI-01: small board is drawn");

    int large[20];
    for (int i = 0; i < 20; i++)
        large[i] = 19 - i;
    ok = print_board(large, 20);
    failures += check(ok && has("(0, 19) (1, 18)") && has("(19, 0)\n") &&
                      !has("Q "), "B-UI-02: large board as coordinates");

    GAConfig config = {0};
    config.n = 4;
    config.population_size = 50;
    config.max_generations = 200;
    config.max_evaluations = 10000;
    config.selection = SELECT_TOURNAMENT;
    config.tournament_size = 3;
    config.crossover_prob = 0.9;
    config.mutation = MUTATE_SWAP;
    config.mutation_prob = 0.1;
    config.elite_count = 2;
    config.seed = 42;

    RunResult result = {0};
    result.solved = true;
    result.reason = STOP_SOLVED;
    result.best.n = 4;
    result.best.board = solution;
    result.generations = 7;
    result.evaluations = 120;
    result.elapsed_ms = 1.5;
    ok = print_result(true, &config, &result);
    failures += check(ok && has("SOLVED (confirmed by the validator)") &&
                      !has("NOT SOLVED") && has("valid solution found") &&
                      has("Best conflicts:  0\n") && has("Generations:     7\n") &&
                      has("120 of at most 10000") && has("1.500 ms") &&
                      has("Random seed:     42\n") && has("[1, 3, 0, 2]"),
                      "B-UI-03: solved run shows every required field");
    failures += check(ok && has("Population size: 50\n") &&
                      has("Max generations: 200\n") &&
                      has("tournament (size 3)") && has("probability 0.90") &&
                      has("swap, probability 0.10 per offspring") &&
                      has("Elite count:     2\n"),
                      "B-UI-04: GA settings are shown");

    int conflicting[4] = {0, 1, 2, 3};
    result.solved = false;
    result.reason = STOP_EVALUATIONS;
    result.best.board = conflicting;
    result.best.conflicts = 6;
    ok = print_result(false, &config, &result);
    failures += check(ok && has("NOT SOLVED within the given limits") &&
                      has("does not prove that no solution exists") &&
                      has("evaluation budget reached") &&
                      has("Best conflicts:  6\n") &&
                      !has("Population size") && !has("Generations"),
                      "B-UI-05: unsolved random search is reported honestly");

    config.n = 3;
    ok = print_result(false, &config, &result);
    failures += check(ok && has("NOT SOLVED") &&
                      has("no solution exists for N = 2 and N = 3") &&
                      !has("does not prove"),
                      "B-UI-07: impossible board size is explained");
    config.n = 4;

    RunResult error = {0};
    error.reason = STOP_ERROR;
    error.best.conflicts = NOT_EVALUATED;
    ok = print_result(false, &config, &error);
    failures += check(ok && has("ERROR") && has("not available") &&
                      !has("SOLVED") && !has("Best board"),
                      "B-UI-06: error run shows no board");
    remove(OUT_PATH);
    return failures;
}
