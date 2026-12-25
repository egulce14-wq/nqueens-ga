#include <stdio.h>

int test_crossover(void);
int test_mutation(void);
int test_replacement(void);
int test_logger(void);
int test_random_search(void);
int test_ui(void);
int test_ga(void);
int test_experiment(void);
int test_rng(void);
int test_individual(void);
int test_population(void);
int test_fitness(void);
int test_validator(void);
int test_selection(void);
int test_menu(void);

/* Testler moduller yazildikca buraya eklenecek. */
int main(void)
{
    int failures = test_rng();
    failures += test_crossover();
    failures += test_mutation();
    failures += test_replacement();
    failures += test_logger();
    failures += test_random_search();
    failures += test_ui();
    failures += test_ga();
    failures += test_experiment();
    failures += test_individual();
    failures += test_population();
    failures += test_fitness();
    failures += test_validator();
    failures += test_selection();
    failures += test_menu();

    printf("Total failures: %d\n", failures);
    return failures == 0 ? 0 : 1;
}
