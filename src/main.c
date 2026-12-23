#include <stdio.h>
#include "random_search.h"
#include "ui.h"

/* Menu yazilana kadar tek bir ornek calistirma */
int main(void)
{
    GAConfig config = {.n = 8, .max_evaluations = 20000, .seed = 42};
    RunResult result;

    printf("N-Queens Genetic Algorithm\n\n");
    if (!random_search_run(&config, &result)) {
        fprintf(stderr, "Random search could not run.\n");
        individual_free(&result.best);
        return 1;
    }
    ui_print_result(stdout, "Random search", false, &config, &result);
    individual_free(&result.best);
    return 0;
}
