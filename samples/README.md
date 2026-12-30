# Sample inputs

Each `.txt` file holds answers for the interactive menu, one answer per line. An empty line keeps the default. Run a file from the project folder, for example:

```bash
make
./build/nqueens < samples/ga_default.txt
```

| File | What it shows | Expected result |
|---|---|---|
| `ga_default.txt` | Genetic algorithm with all defaults (N = 8, seed 42) | Solved after 1 generation and 143 evaluations |
| `ga_n32_solved.txt` | N = 32, mutation probability 0.30, seed 1 | Solved after 94 generations and 8653 evaluations |
| `ga_n32_unsolved.txt` | Same settings with mutation probability 0.02 | Not solved after 20000 evaluations, 2 conflicts left |
| `ga_rank_inversion.txt` | N = 16, rank-based selection, inversion mutation, budget 200000, seed 7 | Solved after 78 generations and 7007 evaluations |
| `random_search.txt` | Random search with all defaults | Solved after 821 evaluations |
| `no_solution_n3.txt` | N = 3, a board without a solution | Not solved, 1 conflict left, with the note that no solution exists |
| `invalid_input.txt` | Letters, a negative number, values out of range and a decimal seed | 6 answers are rejected, then random search runs with the defaults |

`small_experiment.csv` is the expected output of a small batch experiment with 50 runs:

```bash
./build/nqueens experiment --sizes 4,8 --runs 5 --out build/small.csv --no-log
```

Only the column `elapsed_ms` changes from run to run. The boards used as test data are listed in [docs/test_cases.md](../docs/test_cases.md).
