#ifndef CONFIG_H
#define CONFIG_H
#include <stdbool.h>
#include <stdint.h>
#include "individual.h"

typedef enum { SELECT_TOURNAMENT, SELECT_RANK } SelectionMethod;
typedef enum { MUTATE_SWAP, MUTATE_INVERSION } MutationMethod;
typedef enum { STOP_SOLVED, STOP_GENERATIONS, STOP_EVALUATIONS, STOP_ERROR } StopReason;

typedef struct {
    int             n;
    int             population_size;
    int             max_generations;
    long            max_evaluations;
    SelectionMethod selection;
    int             tournament_size;
    double          crossover_prob;
    MutationMethod  mutation;
    double          mutation_prob;   /* yavru basina olasilik */
    int             elite_count;
    uint64_t        seed;
} GAConfig;

typedef struct {
    bool       solved;       /* sadece validator onaylarsa true */
    StopReason reason;
    Individual best;
    int        generations;
    long       evaluations;
    double     elapsed_ms;
} RunResult;
#endif
