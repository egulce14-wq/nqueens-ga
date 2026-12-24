#ifndef GA_H
#define GA_H
#include <stdbool.h>
#include "config.h"
#include "logger.h"

/* Desteklenen sinirlar */
#define GA_MAX_BOARD_SIZE 100
#define GA_MAX_POPULATION 10000

/* Ayarlar gecerliyse NULL, degilse ekrana yazilacak mesaji doner. */
const char *ga_config_error(const GAConfig *config);

/* Genetik algoritmayi calistirir.
   log NULL degilse her nesil icin bir satir yazilir; label ayarin adidir.

   Cozum bulunamamasi hata degildir: true doner, result->solved false kalir.
   Gecersiz ayar, bellek veya kayit hatasinda false doner, reason STOP_ERROR
   olur.

   result->generations: baslangictan sonra uretilen nesil sayisi.
   result->best cagirana aittir, individual_free ile geri verilir. */
bool ga_run(const GAConfig *config, Logger *log, const char *label,
            RunResult *result);
#endif
