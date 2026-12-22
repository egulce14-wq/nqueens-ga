#ifndef INDIVIDUAL_H
#define INDIVIDUAL_H
#include <stdbool.h>
#include "rng.h"

#define NOT_EVALUATED (-1)

typedef struct {
    int  n;
    int *board;      /* board[sutun] = satir, bu bireye ait bellek */
    int  conflicts;  /* NOT_EVALUATED: henuz hesaplanmadi */
} Individual;

bool individual_init(Individual *ind, int n);   /* bellek yoksa false */
void individual_free(Individual *ind);
bool individual_copy(Individual *dst, const Individual *src); /* derin kopya, n esit olmali */
void individual_shuffle(Individual *ind, Rng *rng);           /* rastgele permutasyon */
bool individual_is_permutation(const Individual *ind);
#endif
