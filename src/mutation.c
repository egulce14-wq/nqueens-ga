#include "mutation.h"

/* Birbirinden farkli iki indeks secer. n >= 2 olmali. */
static void pick_two(int n, int *a, int *b, Rng *rng)
{
    *a = rng_int(rng, n);
    *b = rng_int(rng, n - 1);
    if (*b >= *a)
        (*b)++;     /* a'yi atla: her farkli cift esit olasilikli */
}

static void swap_rows(int *board, int i, int j)
{
    int tmp = board[i];
    board[i] = board[j];
    board[j] = tmp;
}

void mutation_swap(Individual *ind, Rng *rng)
{
    if (ind->n < 2)
        return;

    int i, j;
    pick_two(ind->n, &i, &j, rng);
    swap_rows(ind->board, i, j);
    ind->conflicts = NOT_EVALUATED;
}

void mutation_inversion(Individual *ind, Rng *rng)
{
    if (ind->n < 2)
        return;

    int lo, hi;
    pick_two(ind->n, &lo, &hi, rng);
    if (lo > hi) {
        int tmp = lo;
        lo = hi;
        hi = tmp;
    }

    /* Iki uctan ortaya dogru degistirerek ters cevir */
    while (lo < hi) {
        swap_rows(ind->board, lo, hi);
        lo++;
        hi--;
    }
    ind->conflicts = NOT_EVALUATED;
}

bool mutation_apply(Individual *ind, MutationMethod method,
                    double prob, Rng *rng)
{
    if (ind->n < 2 || rng_double(rng) >= prob)
        return false;

    if (method == MUTATE_INVERSION)
        mutation_inversion(ind, rng);
    else
        mutation_swap(ind, rng);
    return true;
}
