#include "menu.h"
#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "experiment.h"
#include "ga.h"
#include "random_search.h"
#include "ui.h"

enum { INPUT_SIZE = 128 };
typedef enum { LINE_OK, LINE_INVALID, LINE_END } LineStatus;

/* Satirin tamamini tuket; uzun veya NUL iceren girdiyi reddet. */
static LineStatus read_line(FILE *in, char *line)
{
    size_t length = 0;
    bool invalid = false, received = false;
    int c;
    while ((c = fgetc(in)) != EOF && c != '\n') {
        received = true;
        if (c == '\0' || length == INPUT_SIZE - 1)
            invalid = true;
        else
            line[length++] = (char)c;
    }
    if (c == EOF && (ferror(in) || !received))
        return LINE_END;
    line[length] = '\0';
    if (invalid)
        return LINE_INVALID;

    /* Bastaki ve sondaki bosluklari temizle. */
    size_t start = 0;
    while (isspace((unsigned char)line[start]))
        start++;
    while (length > start && isspace((unsigned char)line[length - 1]))
        length--;
    memmove(line, line + start, length - start);
    line[length - start] = '\0';
    return LINE_OK;
}

/* Isaretsiz tam sayilari tasma ve kalan karakter kontroluyle oku. */
static bool ask_unsigned(FILE *in, FILE *out, const char *label,
                         uintmax_t minimum, uintmax_t maximum,
                         uintmax_t fallback, bool has_default, uintmax_t *value)
{
    char line[INPUT_SIZE];
    for (;;) {
        if (has_default)
            fprintf(out, "%s [%" PRIuMAX "]: ", label, fallback);
        else
            fprintf(out, "%s: ", label);
        fflush(out);
        LineStatus status = read_line(in, line);
        if (status == LINE_END)
            return false;
        if (status == LINE_OK) {
            if (line[0] == '\0' && has_default) {
                *value = fallback;
                return true;
            }
            if (line[0] >= '0' && line[0] <= '9') {
                char *end;
                errno = 0;
                uintmax_t number = strtoumax(line, &end, 10);
                if (errno == 0 && *end == '\0' &&
                    number >= minimum && number <= maximum) {
                    *value = number;
                    return true;
                }
            }
        }
        fprintf(out, "Invalid input. Enter an integer from %" PRIuMAX
                     " to %" PRIuMAX ".\n", minimum, maximum);
    }
}

static bool ask_probability(FILE *in, FILE *out, const char *label, double *value)
{
    char line[INPUT_SIZE];
    for (;;) {
        fprintf(out, "%s [%.2f]: ", label, *value);
        fflush(out);
        LineStatus status = read_line(in, line);
        if (status == LINE_END)
            return false;
        if (status == LINE_OK) {
            if (line[0] == '\0')
                return true;
            char *end;
            errno = 0;
            double number = strtod(line, &end);
            if (errno == 0 && end != line && *end == '\0' &&
                number >= 0.0 && number <= 1.0) {
                *value = number;
                return true;
            }
        }
        fputs("Invalid input. Enter a probability from 0 to 1.\n", out);
    }
}

/* Her alan icin aralik denetimi yap, sonra tum ayarlari GA ile dogrula. */
static bool ask_ga(FILE *in, FILE *out, GAConfig *config)
{
    uintmax_t v;
    if (!ask_unsigned(in, out, "Board size N", 1, GA_MAX_BOARD_SIZE,
                      (uintmax_t)config->n, true, &v))
        return false;
    config->n = (int)v;
    if (!ask_unsigned(in, out, "Population size", 2, GA_MAX_POPULATION,
                      (uintmax_t)config->population_size, true, &v))
        return false;
    config->population_size = (int)v;
    if (!ask_unsigned(in, out, "Maximum generations", 1, INT_MAX,
                      (uintmax_t)config->max_generations, true, &v))
        return false;
    config->max_generations = (int)v;
    if (!ask_unsigned(in, out, "Evaluation budget", 1, LONG_MAX,
                      (uintmax_t)config->max_evaluations, true, &v))
        return false;
    config->max_evaluations = (long)v;
    if (!ask_unsigned(in, out, "Selection (1=tournament, 2=rank)", 1, 2,
                      config->selection == SELECT_TOURNAMENT ? 1 : 2, true, &v))
        return false;
    config->selection = v == 1 ? SELECT_TOURNAMENT : SELECT_RANK;
    if (config->tournament_size > config->population_size)
        config->tournament_size = config->population_size;
    if (!ask_unsigned(in, out, "Tournament size (used for tournament selection)",
                      1, (uintmax_t)config->population_size,
                      (uintmax_t)config->tournament_size, true, &v))
        return false;
    config->tournament_size = (int)v;
    if (!ask_probability(in, out, "Crossover probability", &config->crossover_prob))
        return false;
    if (!ask_unsigned(in, out, "Mutation (1=swap, 2=inversion)", 1, 2,
                      config->mutation == MUTATE_SWAP ? 1 : 2, true, &v))
        return false;
    config->mutation = v == 1 ? MUTATE_SWAP : MUTATE_INVERSION;
    if (!ask_probability(in, out, "Mutation probability", &config->mutation_prob))
        return false;
    if (config->elite_count >= config->population_size)
        config->elite_count = config->population_size - 1;
    if (!ask_unsigned(in, out, "Elite count", 0,
                      (uintmax_t)(config->population_size - 1),
                      (uintmax_t)config->elite_count, true, &v))
        return false;
    config->elite_count = (int)v;
    if (!ask_unsigned(in, out, "Random seed", 0, UINT64_MAX,
                      config->seed, true, &v))
        return false;
    config->seed = (uint64_t)v;
    return true;
}

static bool ask_random(FILE *in, FILE *out, GAConfig *config)
{
    uintmax_t v;
    if (!ask_unsigned(in, out, "Board size N", 1, GA_MAX_BOARD_SIZE,
                      (uintmax_t)config->n, true, &v))
        return false;
    config->n = (int)v;
    if (!ask_unsigned(in, out, "Evaluation budget", 1, LONG_MAX,
                      (uintmax_t)config->max_evaluations, true, &v))
        return false;
    config->max_evaluations = (long)v;
    if (!ask_unsigned(in, out, "Random seed", 0, UINT64_MAX,
                      config->seed, true, &v))
        return false;
    config->seed = (uint64_t)v;
    return true;
}

int menu_run(FILE *in, FILE *out)
{
    if (in == NULL || out == NULL)
        return 1;
    for (;;) {
        uintmax_t choice;
        fputs("\n1) Genetic algorithm\n2) Random search\n3) Exit\n", out);
        if (!ask_unsigned(in, out, "Choice", 1, 3, 0, false, &choice) ||
            choice == 3)
            break;

        GAConfig config;
        experiment_config('A', 8, 20000, 42, &config);
        bool is_ga = choice == 1;
        fputs("Press Enter to keep each default.\n", out);
        if (is_ga) {
            const char *error;
            do {
                if (!ask_ga(in, out, &config))
                    goto done;
                error = ga_config_error(&config);
                if (error != NULL)
                    fprintf(out, "Invalid settings: %s Please try again.\n", error);
            } while (error != NULL);
        } else if (!ask_random(in, out, &config)) {
            break;
        }

        /* Sonucu hata durumunda da goster, ayrilan bellegi geri ver. */
        RunResult result;
        if (is_ga)
            ga_run(&config, NULL, "menu", &result);
        else
            random_search_run(&config, &result);
        ui_print_result(out, is_ga ? "Genetic algorithm" : "Random search",
                        is_ga, &config, &result);
        individual_free(&result.best);
        if (ferror(out))
            return 1;
    }
done:
    fputs("\nGoodbye.\n", out);
    fflush(out);
    return ferror(in) || ferror(out) ? 1 : 0;
}
