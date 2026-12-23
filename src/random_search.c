#include "random_search.h"
#include <time.h>
#include "fitness.h"
#include "validator.h"

bool random_search_run(const GAConfig *config, RunResult *result)
{
    *result = (RunResult){.reason = STOP_ERROR};
    result->best.conflicts = NOT_EVALUATED;
    if (config->n <= 0 || config->max_evaluations <= 0)
        return false;

    Individual candidate = {0};
    if (!individual_init(&result->best, config->n) ||
        !individual_init(&candidate, config->n)) {
        individual_free(&result->best);
        individual_free(&candidate);
        return false;
    }

    Rng rng;
    rng_seed(&rng, config->seed);
    clock_t start = clock();
    bool ok = true;

    /* Dongu cozumle bitmezse butce bitmis demektir */
    result->reason = STOP_EVALUATIONS;
    while (result->evaluations < config->max_evaluations) {
        /* 1) Rastgele bir dizi uret, 2) cakismalarini say */
        individual_shuffle(&candidate, &rng);
        fitness_evaluate(&candidate, &result->evaluations);

        /* 3) Simdiye kadarki en iyiyi sakla */
        if (result->best.conflicts == NOT_EVALUATED ||
            candidate.conflicts < result->best.conflicts)
            individual_copy(&result->best, &candidate);

        /* 4) Cakisma kalmadiysa validator'a sor ve dur */
        if (candidate.conflicts == 0) {
            if (validate_solution(candidate.board, candidate.n) == VALID_SOLUTION) {
                result->solved = true;
                result->reason = STOP_SOLVED;
            } else {
                /* Fitness 0 dedi ama validator onaylamadi: bunu gizleme */
                result->reason = STOP_ERROR;
                ok = false;
            }
            break;
        }
    }

    /* clock(): programin kullandigi islemci suresi */
    result->elapsed_ms = 1000.0 * (double)(clock() - start) / CLOCKS_PER_SEC;
    individual_free(&candidate);
    return ok;
}
