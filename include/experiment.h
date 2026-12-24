#ifndef EXPERIMENT_H
#define EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "config.h"

#define EXPERIMENT_MAX_SIZES 10
#define EXPERIMENT_MAX_REPETITIONS 1000
#define EXPERIMENT_RANDOM 'R'   /* rastgele aramanin harfi */

typedef struct {
    int         sizes[EXPERIMENT_MAX_SIZES];
    long        budgets[EXPERIMENT_MAX_SIZES];  /* sizes ile ayni sirada */
    int         size_count;
    const char *methods;            /* A, B, C, D ve R harfleri */
    int         repetitions;
    uint64_t    first_seed;         /* seed kurali: first_seed, +1, +2, ... */
    const char *runs_path;
    const char *generations_path;   /* NULL ise nesil kaydi tutulmaz */
} ExperimentPlan;

/* docs/experiment_plan.md'deki 400 calistirmalik plan */
ExperimentPlan experiment_default_plan(void);

/* Bir ayarin butun degerlerini doldurur. Harf bilinmiyorsa false doner. */
bool experiment_config(char method, int n, long max_evaluations,
                       uint64_t seed, GAConfig *config);

/* Komut satiri seceneklerini plana isler: --sizes 4,8 --runs 5 gibi. */
const char *experiment_parse_args(int argc, char **argv, ExperimentPlan *plan);

/* Plan gecerliyse NULL, degilse ekrana yazilacak mesaji doner. */
const char *experiment_plan_error(const ExperimentPlan *plan);

/* Butun calistirmalari yapar ve CSV dosyalarina yazar.
   Var olan dosyanin ustune yazmaz, eski sonuclar kaybolmaz.
   out NULL degilse ilerleme oraya yazilir.
   Basariliysa NULL, degilse hata mesaji doner. */
const char *experiment_run(const ExperimentPlan *plan, FILE *out);
#endif
