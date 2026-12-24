#include "ga.h"
#include <stdlib.h>
#include <time.h>
#include "fitness.h"
#include "replacement.h"
#include "selection.h"
#include "validator.h"

static bool probability_valid(double p)
{
    return p >= 0.0 && p <= 1.0;
}

const char *ga_config_error(const GAConfig *config)
{
    if (config->n < 1 || config->n > GA_MAX_BOARD_SIZE)
        return "Board size must be between 1 and 100.";
    if (config->population_size < 2 ||
        config->population_size > GA_MAX_POPULATION)
        return "Population size must be between 2 and 10000.";
    if (config->max_generations < 1)
        return "Maximum generations must be at least 1.";
    if (config->max_evaluations < 1)
        return "Evaluation budget must be at least 1.";
    if (config->selection != SELECT_TOURNAMENT &&
        config->selection != SELECT_RANK)
        return "Unknown selection method.";
    if (config->selection == SELECT_TOURNAMENT &&
        (config->tournament_size < 1 ||
         config->tournament_size > config->population_size))
        return "Tournament size must be between 1 and the population size.";
    if (!probability_valid(config->crossover_prob))
        return "Crossover probability must be between 0 and 1.";
    if (config->mutation != MUTATE_SWAP && config->mutation != MUTATE_INVERSION)
        return "Unknown mutation operator.";
    if (!probability_valid(config->mutation_prob))
        return "Mutation probability must be between 0 and 1.";
    if (!replacement_elite_valid(config->population_size, config->elite_count))
        return "Elite count must be at least 0 and smaller than the population size.";
    return NULL;
}

typedef enum {
    EVAL_COMPLETE,   /* butun bireylerin puani biliniyor */
    EVAL_SOLVED,
    EVAL_NO_BUDGET,
    EVAL_ERROR
} EvalStatus;

/* Puani bilinmeyen bireyleri sirayla degerlendirir ve en iyiyi saklar.
   Cozum bulununca veya butce bitince hemen durur.
   known: bastan itibaren puani bilinen birey sayisi */
static EvalStatus evaluate_population(Population *pop, long budget,
                                      RunResult *result, int *known)
{
    *known = 0;
    for (int i = 0; i < pop->size; i++) {
        Individual *ind = &pop->members[i];
        /* Elitlerin ve aynen kopyalananlarin puani zaten biliniyor */
        if (ind->conflicts == NOT_EVALUATED) {
            if (result->evaluations >= budget)
                return EVAL_NO_BUDGET;
            fitness_evaluate(ind, &result->evaluations);
            if (result->best.conflicts == NOT_EVALUATED ||
                ind->conflicts < result->best.conflicts)
                individual_copy(&result->best, ind);
        }
        *known = i + 1;

        /* Puan 0 ise validator'a sor; onaylamazsa hatayi gizleme */
        if (ind->conflicts == 0)
            return validate_solution(ind->board, ind->n) == VALID_SOLUTION
                       ? EVAL_SOLVED : EVAL_ERROR;
    }
    return EVAL_COMPLETE;
}

static bool log_generation(Logger *log, const char *label,
                           const GAConfig *config, const Population *pop,
                           int known, const RunResult *result)
{
    if (log == NULL)
        return true;

    /* Arama yarida durduysa sadece puani bilinen bireyler ozetlenir.
       Bu yapi pop'un bellegini gosterir, free edilmez. */
    Population evaluated = {.size = known, .members = pop->members};
    GenerationStats stats;
    return logger_compute_stats(&evaluated, result->generations,
                                result->evaluations, &stats) &&
           logger_write_generation(log, label, config, &stats);
}

static void choose_parents(const Population *pop, const int *order,
                           const GAConfig *config, int *parents, int count,
                           Rng *rng)
{
    for (int i = 0; i < count; i++) {
        if (config->selection == SELECT_TOURNAMENT)
            parents[i] = selection_tournament(pop, config->tournament_size, rng);
        else
            parents[i] = selection_rank(order, pop->size, rng);
    }
}

/* Ana dongu. Hata olursa false doner, reason STOP_ERROR olarak kalir. */
static bool evolve(const GAConfig *config, Logger *log, const char *label,
                   Population *current, Population *next,
                   int *order, int *parents, RunResult *result)
{
    int parent_count = replacement_parent_count(current->size,
                                                config->elite_count);
    Rng rng;
    rng_seed(&rng, config->seed);
    population_randomize(current, &rng);

    for (;;) {
        /* 1) Yeni bireyleri degerlendir ve nesli kaydet */
        int known;
        EvalStatus status = evaluate_population(current, config->max_evaluations,
                                                result, &known);
        if (status == EVAL_ERROR ||
            !log_generation(log, label, config, current, known, result))
            return false;

        /* 2) Durma kosullari */
        if (status == EVAL_SOLVED) {
            result->solved = true;
            result->reason = STOP_SOLVED;
            return true;
        }
        if (result->evaluations >= config->max_evaluations) {
            result->reason = STOP_EVALUATIONS;
            return true;
        }
        if (result->generations >= config->max_generations) {
            result->reason = STOP_GENERATIONS;
            return true;
        }

        /* 3) Sirala, ebeveyn sec, yeni nesli uret */
        selection_rank_order(current, order);
        choose_parents(current, order, config, parents, parent_count, &rng);
        if (!replacement_next_generation(current, next, order, parents,
                                         config, &rng))
            return false;

        /* 4) Iki populasyonun yerini degistir, dizileri kopyalama */
        Population *old = current;
        current = next;
        next = old;
        result->generations++;
    }
}

bool ga_run(const GAConfig *config, Logger *log, const char *label,
            RunResult *result)
{
    *result = (RunResult){.reason = STOP_ERROR};
    result->best.conflicts = NOT_EVALUATED;
    if (ga_config_error(config) != NULL)
        return false;

    clock_t start = clock();
    int size = config->population_size;
    int parent_count = replacement_parent_count(size, config->elite_count);
    Population first = {0}, second = {0};
    int *order = malloc((size_t)size * sizeof *order);
    int *parents = malloc((size_t)parent_count * sizeof *parents);

    bool ok = order != NULL && parents != NULL &&
              population_init(&first, size, config->n) &&
              population_init(&second, size, config->n) &&
              individual_init(&result->best, config->n) &&
              evolve(config, log, label, &first, &second, order, parents,
                     result);

    population_free(&first);
    population_free(&second);
    free(order);
    free(parents);
    result->elapsed_ms = 1000.0 * (double)(clock() - start) / CLOCKS_PER_SEC;
    return ok;
}
