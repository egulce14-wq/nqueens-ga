#ifndef REPLACEMENT_H
#define REPLACEMENT_H
#include <stdbool.h>
#include "config.h"
#include "population.h"

/* Elit sayisi 0 <= elite_count < population_size olmali. */
bool replacement_elite_valid(int population_size, int elite_count);

/* Elitlerden kalan yerleri doldurmak icin gereken ebeveyn sayisi (hep cift). */
int replacement_parent_count(int population_size, int elite_count);

/* current'tan next'i uretir; current hic degismez.
   order:   bireylerin en iyiden en kotuye indeks sirasi
   parents: secilmis ebeveyn indeksleri, replacement_parent_count kadar
   Gecersiz parametre veya bellek hatasinda false doner. */
bool replacement_next_generation(const Population *current, Population *next,
                                 const int *order, const int *parents,
                                 const GAConfig *config, Rng *rng);
#endif
