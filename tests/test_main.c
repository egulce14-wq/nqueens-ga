#include <stdio.h>

int test_rng(void);

/* Testler moduller yazildikca buraya eklenecek. */
int main(void)
{
    int failures = test_rng();

    printf("Total failures: %d\n", failures);
    return failures == 0 ? 0 : 1;
}
