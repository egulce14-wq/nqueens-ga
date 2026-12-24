#include "logger.h"
#include <inttypes.h>
#include <string.h>

const char *selection_name(SelectionMethod method)
{
    switch (method) {
        case SELECT_TOURNAMENT: return "tournament";
        case SELECT_RANK:       return "rank";
    }
    return "unknown";
}

const char *mutation_name(MutationMethod method)
{
    switch (method) {
        case MUTATE_SWAP:      return "swap";
        case MUTATE_INVERSION: return "inversion";
    }
    return "unknown";
}

const char *stop_reason_name(StopReason reason)
{
    switch (reason) {
        case STOP_SOLVED:      return "solved";
        case STOP_GENERATIONS: return "generation_limit";
        case STOP_EVALUATIONS: return "evaluation_limit";
        case STOP_ERROR:       return "error";
    }
    return "unknown";
}

/* Virgul veya tirnak CSV sutunlarini kaydirir */
static bool label_valid(const char *label)
{
    return label != NULL && label[0] != '\0' &&
           strpbrk(label, ",\"\r\n") == NULL;
}

bool logger_compute_stats(const Population *pop, int generation,
                          long evaluations, GenerationStats *stats)
{
    if (pop->size <= 0)
        return false;

    int best = pop->members[0].conflicts;
    int worst = best;
    double sum = 0.0;
    for (int i = 0; i < pop->size; i++) {
        int c = pop->members[i].conflicts;
        if (c == NOT_EVALUATED)
            return false;
        if (c < best)
            best = c;
        if (c > worst)
            worst = c;
        sum += c;
    }

    stats->generation = generation;
    stats->best = best;
    stats->average = sum / pop->size;
    stats->worst = worst;
    stats->evaluations = evaluations;
    return true;
}

static bool open_with_header(Logger *log, const char *path, const char *header)
{
    log->file = fopen(path, "w");
    if (log->file == NULL)
        return false;
    if (fprintf(log->file, "%s\n", header) < 0) {
        logger_close(log);
        return false;
    }
    return true;
}

bool logger_open_generations(Logger *log, const char *path)
{
    return open_with_header(log, path,
        "config,n,seed,generation,best_conflicts,average_conflicts,"
        "worst_conflicts,evaluations");
}

bool logger_open_runs(Logger *log, const char *path)
{
    return open_with_header(log, path,
        "config,n,seed,max_evaluations,population_size,max_generations,"
        "selection,tournament_size,crossover_prob,mutation,mutation_prob,"
        "elite_count,solved,stop_reason,best_conflicts,generations,"
        "evaluations,elapsed_ms,best_board");
}

bool logger_write_generation(Logger *log, const char *label,
                             const GAConfig *config,
                             const GenerationStats *stats)
{
    if (log->file == NULL || !label_valid(label))
        return false;
    return fprintf(log->file, "%s,%d,%" PRIu64 ",%d,%d,%.4f,%d,%ld\n",
                   label, config->n, config->seed, stats->generation,
                   stats->best, stats->average, stats->worst,
                   stats->evaluations) > 0;
}

bool logger_write_run(Logger *log, const char *label, bool is_ga,
                      const GAConfig *config, const RunResult *result)
{
    if (log->file == NULL || !label_valid(label))
        return false;
    FILE *f = log->file;

    fprintf(f, "%s,%d,%" PRIu64 ",%ld,", label, config->n, config->seed,
            config->max_evaluations);
    if (is_ga) {
        fprintf(f, "%d,%d,%s,", config->population_size,
                config->max_generations, selection_name(config->selection));
        /* Turnuva boyutu sadece turnuva seciminde anlamli */
        if (config->selection == SELECT_TOURNAMENT)
            fprintf(f, "%d", config->tournament_size);
        fprintf(f, ",%.4f,%s,%.4f,%d,", config->crossover_prob,
                mutation_name(config->mutation), config->mutation_prob,
                config->elite_count);
    } else {
        fprintf(f, ",,,,,,,,");
    }

    fprintf(f, "%d,%s,", result->solved ? 1 : 0,
            stop_reason_name(result->reason));
    /* Hesaplanmamis deger bos kalir, 0 gibi gosterilmez */
    if (result->best.conflicts != NOT_EVALUATED)
        fprintf(f, "%d", result->best.conflicts);
    fprintf(f, ",%d,%ld,%.3f,", result->generations, result->evaluations,
            result->elapsed_ms);
    if (result->best.board != NULL)
        for (int i = 0; i < result->best.n; i++)
            fprintf(f, "%s%d", i > 0 ? " " : "", result->best.board[i]);
    fprintf(f, "\n");

    return !ferror(f);
}

bool logger_close(Logger *log)
{
    if (log->file == NULL)
        return true;
    bool ok = !ferror(log->file);
    if (fclose(log->file) != 0)
        ok = false;
    log->file = NULL;
    return ok;
}
