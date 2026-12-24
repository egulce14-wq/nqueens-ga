#ifndef LOGGER_H
#define LOGGER_H
#include <stdbool.h>
#include <stdio.h>
#include "config.h"
#include "population.h"

typedef struct {
    FILE *file;
} Logger;

/* Bir neslin ozeti */
typedef struct {
    int    generation;
    int    best;
    double average;
    int    worst;
    long   evaluations;   /* o ana kadarki toplam fitness hesabi */
} GenerationStats;

/* Populasyonun en iyi, ortalama ve en kotu cakisma sayisini bulur.
   Fitness'i hesaplanmamis birey varsa false doner. */
bool logger_compute_stats(const Population *pop, int generation,
                          long evaluations, GenerationStats *stats);

/* Dosyayi acar ve baslik satirini yazar. Ayni adli dosyanin ustune yazar. */
bool logger_open_generations(Logger *log, const char *path);
bool logger_open_runs(Logger *log, const char *path);

/* Her nesil icin bir satir. label: A, B gibi ayar adi; virgul iceremez. */
bool logger_write_generation(Logger *log, const char *label,
                             const GAConfig *config,
                             const GenerationStats *stats);

/* Her calistirma icin bir satir. Rastgele aramada is_ga = false verilir,
   GA'ya ozel sutunlar bos kalir. */
bool logger_write_run(Logger *log, const char *label, bool is_ga,
                      const GAConfig *config, const RunResult *result);

/* Yazma hatasi olduysa false doner. */
bool logger_close(Logger *log);

const char *selection_name(SelectionMethod method);
const char *mutation_name(MutationMethod method);
const char *stop_reason_name(StopReason reason);
#endif
