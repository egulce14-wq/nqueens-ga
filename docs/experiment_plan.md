# Experiment plan

Written on 2026-12-24, before the final solver and the main experiments existed.

## Research question

How do selection method and mutation rate influence the success and search effort of a genetic algorithm for N-Queens?

## Hypotheses

- **H1 (selection):** Rank-based selection (B) solves more runs than tournament selection (A), because weaker individuals keep a chance to reproduce and diversity is preserved.
- **H2 (mutation rate):** The medium rate, 0.10 (A), performs better than the low rate, 0.02 (C), and the high rate, 0.30 (D), because it balances diversity against the loss of good solutions.
- **H3 (baseline):** The genetic algorithm outperforms random search at every tested board size, including the small ones.

The hypotheses were chosen before any pilot or main run and will not be changed afterwards. A rejected hypothesis is reported as rejected.

## Configurations

| Configuration | Selection | Mutation operator | Mutation probability |
|---|---|---|---|
| A (baseline) | Tournament | Swap | 0.10 |
| B | Rank-based | Swap | 0.10 |
| C | Tournament | Swap | 0.02 |
| D | Tournament | Swap | 0.30 |
| random | Random search, no genetic operators | – | – |

A and B differ only in selection. A, C and D differ only in mutation probability.

## Settings kept constant

| Setting | Value |
|---|---|
| Population size | 100 |
| Elite count | 2 |
| Tournament size (A, C, D) | 3 |
| Crossover | Order crossover, probability 0.90 |
| Maximum generations | 10000, high enough that the evaluation budget is the limit that applies |

## Board sizes, budgets and seeds

| N | Evaluation budget per run |
|---|---|
| 4 | 2000 |
| 8 | 20000 |
| 16 | 200000 |
| 32 | 500000 |

- All five methods get the same budget at the same board size.
- Each method runs 20 times per board size with seeds 1 to 20, the same seeds for every method.
- Total: 5 methods x 4 board sizes x 20 seeds = 400 runs.

## Measurements

For every run: settings, seed, solved or not, stop reason, generations, fitness evaluations, elapsed time, best conflict count and best board. Every claimed solution is checked by the independent validator.

For every method and board size we report:

1. Success rate, as solved runs out of 20
2. Fitness evaluations to the first solution: median and interquartile range, **successful runs only**, always shown next to the success rate
3. Execution time: median and interquartile range
4. Best conflict count of the unsuccessful runs

## How the hypotheses are judged

Success rate is compared first. If two methods have the same success rate, the median number of evaluations to a solution is compared. With 20 runs, one run changes the success rate by 5 percentage points, so small differences are described as inconclusive.

## Charts

- Success rate by method and board size
- Evaluations to first solution, successful runs only
- Convergence: best conflict count per generation. Runs that stop early are not extended with zeros; each chart states how many runs are still active.

## Pilot

A small pilot with a temporary prototype was used only to check that the budgets are reasonable. It used 10 separate seeds (900001 to 900010), which are not part of the main experiment. Its results are not evidence for or against the hypotheses.

| N | A | B | C | D | random |
|---|---|---|---|---|---|
| 4 | 10/10 | 10/10 | 10/10 | 10/10 | 10/10 |
| 8 | 10/10 | 10/10 | 10/10 | 10/10 | 10/10 |
| 16 | 7/10 | 7/10 | 5/10 | 9/10 | 3/10 |
| 32 | 5/10 | 4/10 | 2/10 | 8/10 | 0/10 |

The budgets were kept because they leave both solved and unsolved runs at N = 16 and N = 32.

## Known limitations

- **N = 4 cannot separate the methods.** 2 of its 24 permutations are solutions, so a solution normally appears in the random initial population before any genetic operator is used.
- Success rates at N = 8 may also be close to 100% for every method, so evaluations are the more useful measure there.
- Only one value is tested for population size, elite count, tournament size and crossover probability.
- Execution time is measured on a shared cloud machine (GitHub Codespaces) and can vary between runs.

## AI use

Claude proposed the settings and budgets, wrote the pilot prototype and drafted this document. The hypotheses and the number of repetitions were chosen by Elif Gülce.
