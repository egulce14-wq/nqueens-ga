#ifndef FITNESS_H
#define FITNESS_H
#include "individual.h"

/* Capraz cakisan cift sayisi, her cift bir kez (i < j). */
int  fitness_conflicts(const int *board, int n);
/* ind->conflicts degerini yazar ve sayaci 1 artirir. */
void fitness_evaluate(Individual *ind, long *evaluations);
#endif
