#include <stdlib.h>
#include "crossover.h"

void ox_build_child(const int *keep, const int *fill, int *child,
                    int n, int lo, int hi, bool *used)
{
    for (int i = 0; i < n; i++)
        used[i] = false;

    /* 1) Araligi birinci ebeveynden ayni yerlerine kopyala */
    for (int i = lo; i <= hi; i++) {
        child[i] = keep[i];
        used[keep[i]] = true;
    }

    /* 2) Diger ebeveyni araligin bittigi yerden oku, bos yerleri doldur */
    int pos = (hi + 1) % n;
    for (int k = 0; k < n; k++) {
        int value = fill[(hi + 1 + k) % n];
        if (!used[value]) {
            child[pos] = value;
            used[value] = true;
            pos = (pos + 1) % n;
        }
    }
}

bool crossover_ox(const Individual *p1, const Individual *p2,
                  Individual *c1, Individual *c2, double prob, Rng *rng)
{
    /* Crossover atlanirsa cocuklar ebeveynlerin derin kopyasidir */
    if (rng_double(rng) >= prob)
        return individual_copy(c1, p1) && individual_copy(c2, p2);

    int n = p1->n;
    bool *used = malloc((size_t)n * sizeof *used);
    if (used == NULL)
        return false;

    int lo = rng_int(rng, n);
    int hi = rng_int(rng, n);
    if (lo > hi) {
        int tmp = lo;
        lo = hi;
        hi = tmp;
    }

    ox_build_child(p1->board, p2->board, c1->board, n, lo, hi, used);
    ox_build_child(p2->board, p1->board, c2->board, n, lo, hi, used);

    /* Yeni cocuklarin fitness degeri henuz bilinmiyor */
    c1->conflicts = NOT_EVALUATED;
    c2->conflicts = NOT_EVALUATED;

    free(used);
    return true;
}
