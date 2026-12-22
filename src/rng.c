#include "rng.h"

/* SplitMix64: tum islemler isaretsiz 64 bit aritmetik ile yapilir. */
static uint64_t rng_next(Rng *rng)
{
    uint64_t z = (rng->state += UINT64_C(0x9E3779B97F4A7C15));
    z = (z ^ (z >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
    z = (z ^ (z >> 27)) * UINT64_C(0x94D049BB133111EB);
    return z ^ (z >> 31);
}

void rng_seed(Rng *rng, uint64_t seed)
{
    rng->state = seed;
}

int rng_int(Rng *rng, int bound)
{
    if (bound <= 0) {
        return 0;
    }

    uint64_t b = (uint64_t)bound;
    /* Mod alma yanliligini onlemek icin esik altindaki sayilari reddet. */
    uint64_t threshold = (UINT64_C(0) - b) % b;
    uint64_t value;
    do {
        value = rng_next(rng);
    } while (value < threshold);

    return (int)(value % b);
}

double rng_double(Rng *rng)
{
    /* Ust 53 biti [0, 1) araligina donustur. */
    return (double)(rng_next(rng) >> 11) * 0x1.0p-53;
}
