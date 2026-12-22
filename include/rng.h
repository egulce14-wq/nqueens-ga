#ifndef RNG_H
#define RNG_H
#include <stdint.h>

/* Kendi rastgele sayi ureticimiz: ayni seed ayni sonucu verir. */
typedef struct { uint64_t state; } Rng;

void   rng_seed(Rng *rng, uint64_t seed);
int    rng_int(Rng *rng, int bound);   /* 0 .. bound-1, bound > 0 */
double rng_double(Rng *rng);           /* 0.0 <= x < 1.0 */
#endif
