#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "experiment.h"
#include "fitness.h"
#include "validator.h"

#define RUNS_A "build/test_runs_a.csv"
#define RUNS_B "build/test_runs_b.csv"
#define LOG_A "build/test_generations_a.csv"
#define LOG_B "build/test_generations_b.csv"

/* logger_open_runs basligindaki sutunlarin sirasi */
enum {
    COL_CONFIG = 0, COL_N = 1, COL_SEED = 2, COL_BUDGET = 3, COL_SOLVED = 12,
    COL_REASON = 13, COL_CONFLICTS = 14, COL_EVALUATIONS = 16, COL_TIME = 17,
    COL_BOARD = 18, COLUMNS = 19
};

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

/* N = 8 icin 300 deneme: bazi aramalar cozer, bazilari cozemez */
static ExperimentPlan small_plan(const char *runs, const char *generations)
{
    ExperimentPlan plan = experiment_default_plan();
    plan.size_count = 2;
    plan.budgets[0] = 200;
    plan.budgets[1] = 300;
    plan.repetitions = 3;
    plan.first_seed = 10;
    plan.runs_path = runs;
    plan.generations_path = generations;
    return plan;
}

/* Satiri virgullerden boler, bos sutunlar da sayilir */
static int read_row(FILE *f, char *line, int size, char *fields[COLUMNS])
{
    if (fgets(line, size, f) == NULL)
        return 0;
    line[strcspn(line, "\n")] = '\0';
    int count = 0;
    for (char *p = line; p != NULL && count < COLUMNS; count++) {
        fields[count] = p;
        p = strchr(p, ',');
        if (p != NULL)
            *p++ = '\0';
    }
    return count == COLUMNS;
}

/* Kayitli tahtayi yeniden hesapla: dosyadaki sonuc dogru mu? */
static int outcome_is_true(char *fields[COLUMNS], int n, long budget)
{
    int board[8], count = 0;
    char *p = fields[COL_BOARD], *end;
    for (; count < 8; count++, p = end) {
        board[count] = (int)strtol(p, &end, 10);
        if (end == p)
            break;
    }
    if (count != n ||
        fitness_conflicts(board, n) != atoi(fields[COL_CONFLICTS]))
        return 0;

    long evaluations = atol(fields[COL_EVALUATIONS]);
    if (strcmp(fields[COL_SOLVED], "1") == 0)
        return strcmp(fields[COL_REASON], "solved") == 0 &&
               evaluations >= 1 && evaluations <= budget &&
               validate_solution(board, n) == VALID_SOLUTION;
    return strcmp(fields[COL_REASON], "evaluation_limit") == 0 &&
           evaluations == budget && atoi(fields[COL_CONFLICTS]) > 0;
}

/* Her boyut, yontem ve seed icin tam bir satir, dogru sirada */
static int runs_are_complete(const char *path, const ExperimentPlan *plan,
                             int *outcomes_true)
{
    char line[512], *fields[COLUMNS];
    FILE *f = fopen(path, "r");
    if (f == NULL)
        return 0;
    int ok = read_row(f, line, sizeof line, fields);   /* baslik */
    *outcomes_true = ok;
    for (int s = 0; s < plan->size_count; s++) {
        for (const char *m = plan->methods; *m != '\0'; m++) {
            const char code[2] = {*m, '\0'};
            const char *label = *m == EXPERIMENT_RANDOM ? "random" : code;
            for (int i = 0; ok && i < plan->repetitions; i++) {
                ok = read_row(f, line, sizeof line, fields) &&
                     strcmp(fields[COL_CONFIG], label) == 0 &&
                     atoi(fields[COL_N]) == plan->sizes[s] &&
                     strtoull(fields[COL_SEED], NULL, 10) ==
                         plan->first_seed + (uint64_t)i &&
                     atol(fields[COL_BUDGET]) == plan->budgets[s];
                *outcomes_true = *outcomes_true && ok &&
                    outcome_is_true(fields, plan->sizes[s], plan->budgets[s]);
            }
        }
    }
    ok = ok && fgets(line, sizeof line, f) == NULL;    /* fazla satir yok */
    fclose(f);
    return ok;
}

/* Sure disinda butun sutunlar ayni olmali */
static int same_runs(const char *path_a, const char *path_b)
{
    char line_a[512], line_b[512], *a[COLUMNS], *b[COLUMNS];
    FILE *fa = fopen(path_a, "r"), *fb = fopen(path_b, "r");
    int same = fa != NULL && fb != NULL, rows = 0;
    while (same) {
        int more_a = read_row(fa, line_a, sizeof line_a, a);
        int more_b = read_row(fb, line_b, sizeof line_b, b);
        same = more_a == more_b;
        if (!more_a || !more_b)
            break;
        for (int c = 0; c < COLUMNS; c++)
            if (c != COL_TIME && strcmp(a[c], b[c]) != 0)
                same = 0;
        rows++;
    }
    if (fa != NULL)
        fclose(fa);
    if (fb != NULL)
        fclose(fb);
    return same && rows > 1;
}

/* Iki nesil kaydi ayni mi? starts: 0. nesil satiri = GA calistirmasi sayisi */
static int same_logs(const char *path_a, const char *path_b, int *starts)
{
    char a[256], b[256];
    FILE *fa = fopen(path_a, "r"), *fb = fopen(path_b, "r");
    int same = fa != NULL && fb != NULL;
    *starts = 0;
    while (same && fgets(a, sizeof a, fa) != NULL) {
        char label[16];
        int n, generation;
        unsigned long long seed;
        same = fgets(b, sizeof b, fb) != NULL && strcmp(a, b) == 0;
        if (sscanf(a, "%15[^,],%d,%llu,%d,", label, &n, &seed, &generation) == 4 &&
            generation == 0)
            (*starts)++;
    }
    same = same && fgets(b, sizeof b, fb) == NULL;
    if (fa != NULL)
        fclose(fa);
    if (fb != NULL)
        fclose(fb);
    return same;
}

static int exists(const char *path)
{
    FILE *f = fopen(path, "r");
    if (f != NULL)
        fclose(f);
    return f != NULL;
}

/* Ayarlar sadece planlanan yerde ayrilmali */
static int methods_isolate_one_factor(void)
{
    GAConfig a, b, c, d;
    int ok = experiment_config('A', 16, 5000, 3, &a) &&
             experiment_config('B', 16, 5000, 3, &b) &&
             experiment_config('C', 16, 5000, 3, &c) &&
             experiment_config('D', 16, 5000, 3, &d);
    ok = ok && a.selection == SELECT_TOURNAMENT && b.selection == SELECT_RANK &&
         a.mutation_prob == 0.10 && c.mutation_prob == 0.02 &&
         d.mutation_prob == 0.30;
    /* Farkli olmasi gerekeni esitle, geri kalan her sey ayni kalmali */
    b.selection = a.selection;
    c.mutation_prob = d.mutation_prob = a.mutation_prob;
    const GAConfig *others[3] = {&b, &c, &d};
    for (int i = 0; i < 3; i++) {
        const GAConfig *o = others[i];
        ok = ok && o->n == 16 && o->max_evaluations == 5000 && o->seed == 3 &&
             o->population_size == a.population_size &&
             o->max_generations == a.max_generations &&
             o->selection == a.selection &&
             o->tournament_size == a.tournament_size &&
             o->crossover_prob == a.crossover_prob &&
             o->mutation == a.mutation && o->mutation_prob == a.mutation_prob &&
             o->elite_count == a.elite_count;
    }
    return ok;
}

static int default_plan_matches_document(void)
{
    const int sizes[4] = {4, 8, 16, 32};
    const long budgets[4] = {2000, 20000, 200000, 500000};
    ExperimentPlan plan = experiment_default_plan();
    int ok = plan.size_count == 4 && strcmp(plan.methods, "ABCDR") == 0 &&
             plan.repetitions == 20 && plan.first_seed == 1 &&
             experiment_plan_error(&plan) == NULL;
    for (int i = 0; i < 4; i++)
        ok = ok && plan.sizes[i] == sizes[i] && plan.budgets[i] == budgets[i];
    return ok;
}

static int options_are_read(void)
{
    char *args[] = {"--budgets", "100,200", "--sizes", "5,10", "--methods", "AR",
                    "--runs", "7", "--seed", "50", "--out", "x.csv", "--no-log"};
    ExperimentPlan plan = experiment_default_plan();
    int ok = experiment_parse_args(13, args, &plan) == NULL &&
             plan.size_count == 2 && plan.sizes[0] == 5 && plan.sizes[1] == 10 &&
             plan.budgets[0] == 100 && plan.budgets[1] == 200 &&
             strcmp(plan.methods, "AR") == 0 && plan.repetitions == 7 &&
             plan.first_seed == 50 && strcmp(plan.runs_path, "x.csv") == 0 &&
             plan.generations_path == NULL;

    /* Butce verilmezse plandaki, tek verilirse hepsi icin o gecerli */
    char *sizes_only[] = {"--sizes", "8,32"};
    plan = experiment_default_plan();
    ok = ok && experiment_parse_args(2, sizes_only, &plan) == NULL &&
         plan.budgets[0] == 20000 && plan.budgets[1] == 500000;
    char *one_budget[] = {"--sizes", "8,32", "--budgets", "900"};
    plan = experiment_default_plan();
    return ok && experiment_parse_args(4, one_budget, &plan) == NULL &&
           plan.budgets[0] == 900 && plan.budgets[1] == 900;
}

/* Secenek okunurken veya plan kontrol edilirken hata cikmali */
static int bad_options_are_rejected(void)
{
    char *bad[][2] = {
        {"--sizes", "4,,8"}, {"--sizes", "abc"}, {"--sizes", "8,"},
        {"--sizes", "-4"}, {"--sizes", "0"}, {"--sizes", "101"},
        {"--sizes", "8,8"}, {"--sizes", "1,2,3,4,5,6,7,8,9,10,11"},
        {"--budgets", "1,2"}, {"--budgets", "0"},
        {"--methods", "AX"}, {"--methods", "AA"}, {"--methods", ""},
        {"--runs", "0"}, {"--runs", "1001"}, {"--runs", "2,3"},
        {"--seed", "x"}, {"--seed", "99999999999999999999"},
        {"--out", ""}, {"--log", "results/runs.csv"}, {"--speed", "3"}
    };
    int count = (int)(sizeof bad / sizeof bad[0]), rejected = 0;
    for (int i = 0; i < count; i++) {
        ExperimentPlan plan = experiment_default_plan();
        rejected += experiment_parse_args(2, bad[i], &plan) != NULL ||
                    experiment_plan_error(&plan) != NULL;
    }
    char *no_value[] = {"--runs"};
    ExperimentPlan plan = experiment_default_plan();
    return rejected == count && experiment_parse_args(1, no_value, &plan) != NULL;
}

int test_experiment(void)
{
    int failures = 0, outcomes_true = 0, starts = 0;
    const char *paths[4] = {RUNS_A, RUNS_B, LOG_A, LOG_B};
    for (int i = 0; i < 4; i++)
        remove(paths[i]);

    ExperimentPlan plan = small_plan(RUNS_A, LOG_A);
    int ok = experiment_run(&plan, NULL) == NULL;
    failures += check(ok && runs_are_complete(RUNS_A, &plan, &outcomes_true),
                      "B-EXP-01: one row for every size, method and seed");
    failures += check(ok && outcomes_true,
                      "B-EXP-02: saved boards prove every saved outcome");

    ExperimentPlan again = small_plan(RUNS_B, LOG_B);
    ok = ok && experiment_run(&again, NULL) == NULL;
    failures += check(ok && same_runs(RUNS_A, RUNS_B) &&
                      same_logs(LOG_A, LOG_B, &starts),
                      "B-EXP-03: repeating the experiment gives the same results");
    failures += check(ok && starts == 2 * 4 * 3,
                      "B-EXP-04: generation log covers every GA run");

    /* Ayni dosya adi: eski sonuclar korunmali */
    failures += check(ok && experiment_run(&plan, NULL) != NULL &&
                      same_runs(RUNS_A, RUNS_B),
                      "B-EXP-05: existing results are not overwritten");

    failures += check(methods_isolate_one_factor(),
                      "B-EXP-06: methods differ in one planned factor");
    failures += check(default_plan_matches_document(),
                      "B-EXP-07: default plan matches the experiment plan");
    failures += check(options_are_read(), "B-EXP-08: options are read");
    failures += check(bad_options_are_rejected(),
                      "B-EXP-09: invalid options are rejected");

    for (int i = 0; i < 4; i++)
        remove(paths[i]);
    plan = small_plan(RUNS_A, "no_such_folder/log.csv");
    ok = experiment_run(&plan, NULL) != NULL && !exists(RUNS_A);
    plan = small_plan("no_such_folder/runs.csv", NULL);
    failures += check(ok && experiment_run(&plan, NULL) != NULL,
                      "B-EXP-10: missing output folder is reported");
    return failures;
}
