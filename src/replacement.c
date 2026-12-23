#include "replacement.h"
#include "crossover.h"
#include "mutation.h"

bool replacement_elite_valid(int population_size, int elite_count)
{
    return elite_count >= 0 && elite_count < population_size;
}

int replacement_parent_count(int population_size, int elite_count)
{
    int offspring = population_size - elite_count;
    /* Her cift iki cocuk verir; tek sayida cocuk gerekiyorsa yukari yuvarla */
    return offspring + offspring % 2;
}

bool replacement_next_generation(const Population *current, Population *next,
                                 const int *order, const int *parents,
                                 const GAConfig *config, Rng *rng)
{
    int size = current->size;
    int elites = config->elite_count;
    if (current == next || next->size != size ||
        !replacement_elite_valid(size, elites))
        return false;

    /* 1) En iyi bireyleri oldugu gibi yeni nesle kopyala */
    for (int i = 0; i < elites; i++)
        if (!individual_copy(&next->members[i], &current->members[order[i]]))
            return false;

    /* Son ciftte tek yer kalirsa ikinci cocuk buraya yazilir ve atilir */
    Individual spare = {0};
    if (!individual_init(&spare, current->members[0].n))
        return false;

    /* 2) Kalan yerleri ikiser ikiser cocuklarla doldur */
    bool ok = true;
    int p = 0;
    for (int i = elites; ok && i < size; i += 2) {
        const Individual *mother = &current->members[parents[p]];
        const Individual *father = &current->members[parents[p + 1]];
        Individual *child1 = &next->members[i];
        Individual *child2 = (i + 1 < size) ? &next->members[i + 1] : &spare;
        p += 2;

        ok = crossover_ox(mother, father, child1, child2,
                          config->crossover_prob, rng);
        if (ok) {
            mutation_apply(child1, config->mutation, config->mutation_prob, rng);
            mutation_apply(child2, config->mutation, config->mutation_prob, rng);
        }
    }

    individual_free(&spare);
    return ok;
}
