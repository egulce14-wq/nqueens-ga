#include <stdio.h>
#include <string.h>
#include "experiment.h"
#include "menu.h"

static int run_experiment(int argc, char **argv)
{
    ExperimentPlan plan = experiment_default_plan();
    const char *error = experiment_parse_args(argc, argv, &plan);
    if (error == NULL)
        error = experiment_run(&plan, stdout);
    if (error != NULL) {
        fprintf(stderr, "%s\n", error);
        fprintf(stderr,
                "Options: --sizes 4,8 --budgets 2000,20000 --methods ABCDR "
                "--runs 20 --seed 1 --out FILE --log FILE --no-log\n");
        return 1;
    }
    printf("Results: %s\n", plan.runs_path);
    if (plan.generations_path != NULL)
        printf("Generation log: %s\n", plan.generations_path);
    return 0;
}

int main(int argc, char **argv)
{
    printf("N-Queens Genetic Algorithm\n\n");
    fflush(stdout);
    if (argc > 1 && strcmp(argv[1], "experiment") == 0)
        return run_experiment(argc - 2, argv + 2);
    if (argc == 1)
        return menu_run(stdin, stdout);
    fprintf(stderr, "Usage: %s [experiment [options]]\n", argv[0]);
    return 1;
}
