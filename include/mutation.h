#ifndef MUTATION_H
#define MUTATION_H
#include <stdbool.h>
#include "config.h"
#include "individual.h"

/* Iki farkli sutundaki vezirlerin satirlarini degistirir. */
void mutation_swap(Individual *ind, Rng *rng);

/* Rastgele lo..hi araligini (lo < hi) ters cevirir. */
void mutation_inversion(Individual *ind, Rng *rng);

/* prob, yavru basina olasiliktir. Mutasyon uygulandiysa true doner. */
bool mutation_apply(Individual *ind, MutationMethod method,
                    double prob, Rng *rng);
#endif
