#include "ui.h"
#include <inttypes.h>
#include "logger.h"

static const char *stop_reason_text(StopReason reason)
{
    switch (reason) {
        case STOP_SOLVED:      return "valid solution found";
        case STOP_GENERATIONS: return "generation limit reached";
        case STOP_EVALUATIONS: return "evaluation budget reached";
        case STOP_ERROR:       return "error";
    }
    return "unknown";
}

void ui_print_board(FILE *out, const int *board, int n)
{
    if (n > UI_MAX_DRAWN_BOARD) {
        fprintf(out, "Queens as (column, row):\n");
        for (int col = 0; col < n; col++) {
            /* Her satira 8 vezir */
            bool line_end = col % 8 == 7 || col == n - 1;
            fprintf(out, "(%d, %d)%s", col, board[col], line_end ? "\n" : " ");
        }
        return;
    }

    /* Ustte sutun numaralari, solda satir numaralari */
    fprintf(out, "   ");
    for (int col = 0; col < n; col++)
        fprintf(out, "%3d", col);
    fprintf(out, "\n");
    for (int row = 0; row < n; row++) {
        fprintf(out, "%3d", row);
        for (int col = 0; col < n; col++)
            fprintf(out, "  %c", board[col] == row ? 'Q' : '.');
        fprintf(out, "\n");
    }
}

static void print_outcome(FILE *out, int n, const RunResult *result)
{
    if (result->solved) {
        fprintf(out, "Result:          SOLVED (confirmed by the validator)\n");
    } else if (result->reason == STOP_ERROR) {
        fprintf(out, "Result:          ERROR (the run did not finish correctly)\n");
    } else {
        fprintf(out, "Result:          NOT SOLVED within the given limits\n");
        /* Basarisiz arama, cozum olmadiginin kaniti degildir */
        if (n == 2 || n == 3)
            fprintf(out, "                 (no solution exists for N = 2 and N = 3)\n");
        else
            fprintf(out, "                 (this does not prove that no solution exists)\n");
    }
    fprintf(out, "Stop reason:     %s\n", stop_reason_text(result->reason));
}

static void print_ga_settings(FILE *out, const GAConfig *config)
{
    fprintf(out, "Population size: %d\n", config->population_size);
    fprintf(out, "Max generations: %d\n", config->max_generations);
    fprintf(out, "Selection:       %s", selection_name(config->selection));
    if (config->selection == SELECT_TOURNAMENT)
        fprintf(out, " (size %d)", config->tournament_size);
    fprintf(out, "\nCrossover:       probability %.2f\n", config->crossover_prob);
    fprintf(out, "Mutation:        %s, probability %.2f per offspring\n",
            mutation_name(config->mutation), config->mutation_prob);
    fprintf(out, "Elite count:     %d\n", config->elite_count);
}

void ui_print_result(FILE *out, const char *method, bool is_ga,
                     const GAConfig *config, const RunResult *result)
{
    const Individual *best = &result->best;

    fprintf(out, "--- %s ---\n", method);
    print_outcome(out, config->n, result);
    if (best->conflicts == NOT_EVALUATED)
        fprintf(out, "Best conflicts:  not available\n");
    else
        fprintf(out, "Best conflicts:  %d\n", best->conflicts);
    if (is_ga)
        fprintf(out, "Generations:     %d\n", result->generations);
    fprintf(out, "Evaluations:     %ld of at most %ld\n", result->evaluations,
            config->max_evaluations);
    fprintf(out, "Elapsed time:    %.3f ms\n", result->elapsed_ms);
    fprintf(out, "Board size:      %d\n", config->n);
    fprintf(out, "Random seed:     %" PRIu64 "\n", config->seed);
    if (is_ga)
        print_ga_settings(out, config);

    if (best->board == NULL)
        return;
    fprintf(out, "Best board:      [");
    for (int i = 0; i < best->n; i++)
        fprintf(out, "%s%d", i > 0 ? ", " : "", best->board[i]);
    fprintf(out, "]\n\n");
    ui_print_board(out, best->board, best->n);
}
