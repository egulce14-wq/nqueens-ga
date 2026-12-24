#include "experiment.h"
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "ga.h"
#include "logger.h"
#include "random_search.h"

/* A referans ayardir; digerleri ondan tek bir seyde ayrilir */
static const struct {
    char            code;
    SelectionMethod selection;
    double          mutation_prob;
} METHODS[] = {
    {'A', SELECT_TOURNAMENT, 0.10},
    {'B', SELECT_RANK,       0.10},
    {'C', SELECT_TOURNAMENT, 0.02},
    {'D', SELECT_TOURNAMENT, 0.30},
};
enum { METHOD_COUNT = sizeof METHODS / sizeof METHODS[0] };

bool experiment_config(char method, int n, long max_evaluations,
                       uint64_t seed, GAConfig *config)
{
    *config = (GAConfig){
        .n = n,
        .population_size = 100,
        .max_generations = 10000,
        .max_evaluations = max_evaluations,
        .selection = SELECT_TOURNAMENT,
        .tournament_size = 3,
        .crossover_prob = 0.90,
        .mutation = MUTATE_SWAP,
        .mutation_prob = 0.10,
        .elite_count = 2,
        .seed = seed
    };
    /* Rastgele arama sadece n, butce ve seed kullanir */
    if (method == EXPERIMENT_RANDOM)
        return true;

    for (int i = 0; i < METHOD_COUNT; i++) {
        if (METHODS[i].code == method) {
            config->selection = METHODS[i].selection;
            config->mutation_prob = METHODS[i].mutation_prob;
            return true;
        }
    }
    return false;
}

/* Planda yazan butceler; ara boyutlar bir ustteki butceyi alir */
static long default_budget(int n)
{
    if (n <= 4)
        return 2000;
    if (n <= 8)
        return 20000;
    if (n <= 16)
        return 200000;
    return 500000;
}

ExperimentPlan experiment_default_plan(void)
{
    ExperimentPlan plan = {
        .sizes = {4, 8, 16, 32},
        .size_count = 4,
        .methods = "ABCDR",
        .repetitions = 20,
        .first_seed = 1,
        .runs_path = "results/runs.csv",
        .generations_path = "results/generations.csv"
    };
    for (int i = 0; i < plan.size_count; i++)
        plan.budgets[i] = default_budget(plan.sizes[i]);
    return plan;
}

/* "4,8,16" gibi bir listeyi okur. Sadece pozitif tam sayilar gecerlidir. */
static bool parse_list(const char *text, long *values, int max, int *count)
{
    *count = 0;
    for (;;) {
        char *end;
        if (*text < '0' || *text > '9' || *count == max)
            return false;
        errno = 0;
        long value = strtol(text, &end, 10);
        if (errno != 0 || value < 1)
            return false;
        values[(*count)++] = value;
        if (*end == '\0')
            return true;
        if (*end != ',')
            return false;
        text = end + 1;
    }
}

const char *experiment_parse_args(int argc, char **argv, ExperimentPlan *plan)
{
    long budgets[EXPERIMENT_MAX_SIZES], values[EXPERIMENT_MAX_SIZES];
    int budget_count = 0, count;

    for (int i = 0; i < argc; i++) {
        const char *option = argv[i];
        if (strcmp(option, "--no-log") == 0) {
            plan->generations_path = NULL;
            continue;
        }
        if (++i == argc)
            return "Every option except --no-log needs a value.";
        const char *value = argv[i];

        if (strcmp(option, "--sizes") == 0) {
            if (!parse_list(value, values, EXPERIMENT_MAX_SIZES, &count))
                return "--sizes needs up to 10 board sizes, for example 4,8,16.";
            for (int k = 0; k < count; k++) {
                plan->sizes[k] = values[k] > GA_MAX_BOARD_SIZE
                                     ? GA_MAX_BOARD_SIZE + 1 : (int)values[k];
                plan->budgets[k] = default_budget(plan->sizes[k]);
            }
            plan->size_count = count;
        } else if (strcmp(option, "--budgets") == 0) {
            if (!parse_list(value, budgets, EXPERIMENT_MAX_SIZES, &budget_count))
                return "--budgets needs positive numbers, for example 2000,20000.";
        } else if (strcmp(option, "--runs") == 0) {
            if (!parse_list(value, values, 1, &count) || values[0] > INT_MAX)
                return "--runs needs one positive number.";
            plan->repetitions = (int)values[0];
        } else if (strcmp(option, "--seed") == 0) {
            if (!parse_list(value, values, 1, &count))
                return "--seed needs one positive number.";
            plan->first_seed = (uint64_t)values[0];
        } else if (strcmp(option, "--methods") == 0) {
            plan->methods = value;
        } else if (strcmp(option, "--out") == 0) {
            plan->runs_path = value;
        } else if (strcmp(option, "--log") == 0) {
            plan->generations_path = value;
        } else {
            return "Unknown option.";
        }
    }

    /* Tek butce verildiyse butun boyutlar icin gecerlidir */
    if (budget_count != 0 && budget_count != 1 && budget_count != plan->size_count)
        return "Give one budget, or one budget for every board size.";
    for (int k = 0; budget_count != 0 && k < plan->size_count; k++)
        plan->budgets[k] = budgets[budget_count == 1 ? 0 : k];
    return NULL;
}

const char *experiment_plan_error(const ExperimentPlan *plan)
{
    if (plan->size_count < 1 || plan->size_count > EXPERIMENT_MAX_SIZES)
        return "The number of board sizes must be between 1 and 10.";
    if (plan->repetitions < 1 || plan->repetitions > EXPERIMENT_MAX_REPETITIONS)
        return "The number of runs must be between 1 and 1000.";
    if (plan->runs_path == NULL || plan->runs_path[0] == '\0')
        return "An output file name is needed.";
    if (plan->generations_path != NULL &&
        strcmp(plan->generations_path, plan->runs_path) == 0)
        return "The two output files must have different names.";

    if (plan->methods == NULL || plan->methods[0] == '\0')
        return "Choose at least one method from A, B, C, D and R.";
    for (const char *m = plan->methods; *m != '\0'; m++) {
        GAConfig config;
        if (!experiment_config(*m, 8, 1, 1, &config))
            return "Methods must be chosen from A, B, C, D and R.";
        if (strchr(m + 1, *m) != NULL)
            return "Each method can be chosen only once.";
    }

    for (int i = 0; i < plan->size_count; i++) {
        GAConfig config;
        experiment_config('A', plan->sizes[i], plan->budgets[i], 1, &config);
        const char *error = ga_config_error(&config);
        if (error != NULL)
            return error;
        for (int j = 0; j < i; j++)
            if (plan->sizes[j] == plan->sizes[i])
                return "Each board size can be chosen only once.";
    }
    return NULL;
}

static bool file_exists(const char *path)
{
    FILE *f = path == NULL ? NULL : fopen(path, "r");
    if (f == NULL)
        return false;
    fclose(f);
    return true;
}

/* Tek bir calistirma. Hatali biten calistirma da kaydedilir. */
static bool run_once(char method, const GAConfig *config, Logger *generations,
                     Logger *runs, bool *solved)
{
    bool is_ga = method != EXPERIMENT_RANDOM;
    const char code[2] = {method, '\0'};
    const char *label = is_ga ? code : "random";
    RunResult result;

    bool ok = is_ga ? ga_run(config, generations, label, &result)
                    : random_search_run(config, &result);
    ok = logger_write_run(runs, label, is_ga, config, &result) && ok;
    *solved = result.solved;
    individual_free(&result.best);
    return ok;
}

const char *experiment_run(const ExperimentPlan *plan, FILE *out)
{
    const char *error = experiment_plan_error(plan);
    if (error != NULL)
        return error;
    if (file_exists(plan->runs_path) || file_exists(plan->generations_path))
        return "An output file already exists. Move it or choose another name.";

    Logger runs = {0}, generations = {0};
    bool keep_log = plan->generations_path != NULL;
    if (!logger_open_runs(&runs, plan->runs_path))
        return "An output file could not be created. Does the folder exist?";
    if (keep_log && !logger_open_generations(&generations, plan->generations_path)) {
        logger_close(&runs);
        remove(plan->runs_path);    /* bos dosya birakma */
        return "An output file could not be created. Does the folder exist?";
    }

    bool ok = true;
    for (int s = 0; ok && s < plan->size_count; s++) {
        for (const char *m = plan->methods; ok && *m != '\0'; m++) {
            int solved_count = 0;
            for (int i = 0; ok && i < plan->repetitions; i++) {
                /* Her yontem ayni boyutta ayni butceyi ve ayni seed'leri alir */
                GAConfig config;
                bool solved = false;
                experiment_config(*m, plan->sizes[s], plan->budgets[s],
                                  plan->first_seed + (uint64_t)i, &config);
                ok = run_once(*m, &config, keep_log ? &generations : NULL,
                              &runs, &solved);
                solved_count += solved;
            }
            if (ok && out != NULL) {
                fprintf(out, "N = %3d   method %c   %d of %d solved\n",
                        plan->sizes[s], *m, solved_count, plan->repetitions);
                fflush(out);
            }
        }
    }

    /* Kapanirken de yazma hatasi cikabilir, ornegin disk doluysa */
    ok = logger_close(&runs) && ok;
    ok = logger_close(&generations) && ok;
    return ok ? NULL : "The experiment stopped: a run or a file write failed.";
}
