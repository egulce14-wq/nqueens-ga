#ifndef CROSSOVER_H
#define CROSSOVER_H
#include <stdbool.h>
#include "individual.h"

/* OX: lo..hi araligini keep'ten, kalanini fill'den alarak tek cocuk uretir.
   used: n elemanli gecici dizi. */
void ox_build_child(const int *keep, const int *fill, int *child,
                    int n, int lo, int hi, bool *used);

/* Iki cocuk uretir. Cocuklar onceden individual_init ile hazirlanmis olmali.
   Bellek ayrilamazsa false doner. */
bool crossover_ox(const Individual *p1, const Individual *p2,
                  Individual *c1, Individual *c2, double prob, Rng *rng);
#endif
