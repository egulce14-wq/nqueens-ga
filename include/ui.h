#ifndef UI_H
#define UI_H
#include <stdbool.h>
#include <stdio.h>
#include "config.h"

/* Bu boyuta kadar tahta cizilir, daha buyuklerde koordinat listesi yazilir. */
#define UI_MAX_DRAWN_BOARD 16

void ui_print_board(FILE *out, const int *board, int n);

/* Bir calistirmanin sonucunu, ayarlarini ve en iyi tahtasini yazar.
   Rastgele aramada is_ga = false verilir, GA ayarlari yazilmaz. */
void ui_print_result(FILE *out, const char *method, bool is_ga,
                     const GAConfig *config, const RunResult *result);
#endif
