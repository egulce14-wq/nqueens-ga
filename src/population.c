#include "population.h"
#include <stdlib.h>

bool population_init(Population *pop, int size, int n)
{
    if (pop == NULL) {
        return false;
    }
    /* Yeni veya serbest birakilmis popülasyon icin baslangic. */
    *pop = (Population){0};
    if (size <= 0 || n <= 0 || (size_t)size > SIZE_MAX / sizeof(Individual)) {
        return false;
    }
    pop->members = calloc((size_t)size, sizeof *pop->members);
    if (pop->members == NULL) {
        return false;
    }
    /* Her bireyin kendi tahtasi icin ayri bellek ayir. */
    for (int i = 0; i < size; ++i) {
        if (!individual_init(&pop->members[i], n)) {
            population_free(pop);
            return false;
        }
        ++pop->size;
    }
    return true;
}

void population_free(Population *pop)
{
    if (pop == NULL) {
        return;
    }
    if (pop->members != NULL) {
        for (int i = 0; i < pop->size; ++i) {
            individual_free(&pop->members[i]);
        }
        free(pop->members);
    }
    *pop = (Population){0};
}

void population_randomize(Population *pop, Rng *rng)
{
    if (pop == NULL || pop->members == NULL || rng == NULL) {
        return;
    }
    for (int i = 0; i < pop->size; ++i) {
        individual_shuffle(&pop->members[i], rng);
    }
}
