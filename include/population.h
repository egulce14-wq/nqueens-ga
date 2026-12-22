#ifndef POPULATION_H
#define POPULATION_H
#include "individual.h"

typedef struct {
    int         size;
    Individual *members;
} Population;

bool population_init(Population *pop, int size, int n);
void population_free(Population *pop);
void population_randomize(Population *pop, Rng *rng);
#endif
