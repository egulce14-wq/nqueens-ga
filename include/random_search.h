#ifndef RANDOM_SEARCH_H
#define RANDOM_SEARCH_H
#include <stdbool.h>
#include "config.h"

/* Karsilastirma yontemi: rastgele diziler dener, en iyisini saklar.
   Ayarlardan sadece n, max_evaluations ve seed kullanilir.

   Cozum bulunamamasi hata degildir: true doner, result->solved false kalir.
   Gecersiz ayarda veya bellek yoksa false doner, reason STOP_ERROR olur.

   result->best icin bellek ayrilir. Is bitince cagiran taraf
   individual_free(&result->best) ile geri verir. */
bool random_search_run(const GAConfig *config, RunResult *result);
#endif
