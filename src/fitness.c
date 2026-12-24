#include "fitness.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

int fitness_conflicts(const int *board, int n)
{
    if (board == NULL || n <= 0) {
        return NOT_EVALUATED;
    }
    int conflicts = 0;
    /* Her vezir ciftini sadece bir kez karsilastir. */
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int64_t row_diff = (int64_t)board[i] - board[j];
            int64_t col_diff = (int64_t)j - i;
            if (row_diff == col_diff || row_diff == -col_diff) {
                if (conflicts == INT_MAX) {
                    return NOT_EVALUATED;
                }
                ++conflicts;
            }
        }
    }
    return conflicts;
}

void fitness_evaluate(Individual *ind, long *evaluations)
{
    if (ind == NULL) {
        return;
    }
    ind->conflicts = fitness_conflicts(ind->board, ind->n);
    if (evaluations != NULL && *evaluations < LONG_MAX) {
        ++*evaluations;
    }
}
