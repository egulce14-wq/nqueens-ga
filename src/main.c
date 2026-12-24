#include <stdio.h>
#include "ga.h"
#include "ui.h"

/* Menu yazilana kadar tek bir ornek calistirma */
int main(void)
{
    GAConfig config = {
        .n = 8,
        .population_size = 100,
        .max_generations = 10000,
        .max_evaluations = 20000,
        .selection = SELECT_TOURNAMENT,
        .tournament_size = 3,
        .crossover_prob = 0.90,
        .mutation = MUTATE_SWAP,
        .mutation_prob = 0.10,
        .elite_count = 2,
        .seed = 42
    };
    RunResult result;

    printf("N-Queens Genetic Algorithm\n\n");
    bool ok = ga_run(&config, NULL, "A", &result);
    ui_print_result(stdout, "Genetic algorithm", true, &config, &result);
    individual_free(&result.best);
    return ok ? 0 : 1;
}
