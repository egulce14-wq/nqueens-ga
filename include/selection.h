#ifndef SELECTION_H
#define SELECTION_H
#include "population.h"

/* order[0] en iyi bireyin indeksi olacak sekilde siralar. */
void selection_rank_order(const Population *pop, int *order);
/* Ikisi de secilen ebeveynin indeksini dondurur. */
int  selection_tournament(const Population *pop, int tournament_size, Rng *rng);
int  selection_rank(const int *order, int size, Rng *rng);
#endif
