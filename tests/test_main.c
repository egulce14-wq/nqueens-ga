#include <stdio.h>

int test_crossover(void);
int test_mutation(void);
int test_rng(void);
int test_individual(void);

/* Testler moduller yazildikca buraya eklenecek. */
int main(void)
{
    int failures = test_rng();
    failures += test_crossover();
    failures += test_mutation();
    failures += test_individual();

    printf("Total failures: %d\n", failures);
    return failures == 0 ? 0 : 1;
}
