#include "individual.h"
#include <stdlib.h>
#include <string.h>

bool individual_init(Individual *ind, int n)
{
    if (ind == NULL) {
        return false;
    }
    /* Yeni veya daha once serbest birakilmis birey icin baslangic. */
    *ind = (Individual){.n = 0, .board = NULL, .conflicts = NOT_EVALUATED};
    if (n <= 0 || (size_t)n > SIZE_MAX / sizeof(int)) {
        return false;
    }
    ind->board = malloc((size_t)n * sizeof *ind->board);
    if (ind->board == NULL) {
        return false;
    }
    ind->n = n;
    /* Karistirmadan once gecerli bir permutasyon olustur. */
    for (int i = 0; i < n; ++i) {
        ind->board[i] = i;
    }
    return true;
}

void individual_free(Individual *ind)
{
    if (ind == NULL) {
        return;
    }
    free(ind->board);
    *ind = (Individual){.n = 0, .board = NULL, .conflicts = NOT_EVALUATED};
}

bool individual_copy(Individual *dst, const Individual *src)
{
    if (dst == NULL || src == NULL || dst->board == NULL ||
        src->board == NULL || dst->n != src->n || src->n <= 0) {
        return false;
    }
    if (dst != src) {
        /* Isaretcinin kendisini degil, dizinin icerigini kopyala. */
        memcpy(dst->board, src->board, (size_t)src->n * sizeof *src->board);
        dst->conflicts = src->conflicts;
    }
    return true;
}

void individual_shuffle(Individual *ind, Rng *rng)
{
    if (ind == NULL || ind->board == NULL || ind->n <= 0 || rng == NULL) {
        return;
    }
    /* Fisher-Yates: bastan gecerli bir permutasyon uret. */
    for (int i = 0; i < ind->n; ++i) {
        ind->board[i] = i;
    }
    for (int i = ind->n - 1; i > 0; --i) {
        int j = rng_int(rng, i + 1);
        int temp = ind->board[i];
        ind->board[i] = ind->board[j];
        ind->board[j] = temp;
    }
    ind->conflicts = NOT_EVALUATED;
}

bool individual_is_permutation(const Individual *ind)
{
    if (ind == NULL || ind->board == NULL || ind->n <= 0) {
        return false;
    }
    /* Aralik ve tekrar kontrolu; ek bellek gerektirmez. */
    for (int i = 0; i < ind->n; ++i) {
        if (ind->board[i] < 0 || ind->board[i] >= ind->n) {
            return false;
        }
        for (int j = 0; j < i; ++j) {
            if (ind->board[i] == ind->board[j]) {
                return false;
            }
        }
    }
    return true;
}
