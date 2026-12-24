#include "selection.h"
#include <stdlib.h>

/* qsort, karsilastirma fonksiyonuna sadece iki eleman verir.
   Cakisma sayilarina ulasabilmek icin siralanan bireyler burada tutulur. */
static const Individual *members_to_sort;

static int compare_by_conflicts(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    int difference = members_to_sort[a].conflicts - members_to_sort[b].conflicts;
    /* Esitlikte kucuk indeks once: siralama her bilgisayarda ayni olsun */
    return difference != 0 ? difference : a - b;
}

void selection_rank_order(const Population *pop, int *order)
{
    for (int i = 0; i < pop->size; i++)
        order[i] = i;
    members_to_sort = pop->members;
    qsort(order, (size_t)pop->size, sizeof *order, compare_by_conflicts);
}

int selection_tournament(const Population *pop, int tournament_size, Rng *rng)
{
    /* Rastgele adaylar cek, cakismasi en az olan kazansin.
       Ayni birey birden fazla kez cekilebilir. */
    int winner = rng_int(rng, pop->size);
    for (int i = 1; i < tournament_size; i++) {
        int rival = rng_int(rng, pop->size);
        if (pop->members[rival].conflicts < pop->members[winner].conflicts)
            winner = rival;
    }
    return winner;
}

int selection_rank(const int *order, int size, Rng *rng)
{
    /* En iyinin size, ikincinin size - 1, ..., en kotunun 1 bileti var.
       Bilet sayisi siradan gelir, cakisma sayisindan degil: cakisma sayisi
       agirlik olsaydi kotu bireyler kayirilirdi. */
    int ticket = rng_int(rng, size * (size + 1) / 2);
    int position = 0;
    while (ticket >= size - position) {
        ticket -= size - position;
        position++;
    }
    return order[position];
}
