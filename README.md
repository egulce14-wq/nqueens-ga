# nqueens-ga

CS3005 term project: a genetic algorithm solver and experimental analysis platform for the N-Queens problem, written in C.

- Authors: Elif Gülce Yılmaz(230201055) and Yağmur Durmuş (230201062)
- Report: [docs/report.pdf](docs/report.pdf)
- Demonstration video (14 minutes 33 seconds): [Google Drive](https://drive.google.com/drive/folders/1W65zUlUVzbgmK2XongTTsWPditFAD0fw)

## Requirements
- gcc (C11) and make
- Optional: valgrind (memory checks, Linux only)
- Optional: Python 3 (summary tables, no extra packages needed)

## Getting started
### GitHub Codespaces (no installation)
We use GitHub Codespaces, an online IDE, because one of us works on Windows and the other on a Mac. It gives both of us the same Linux environment and the same compiler.

1. On the repository page, choose **Code > Codespaces > Create codespace on main**.
2. In the terminal, run `make run`.
3. For memory checks, install valgrind once: `sudo apt update && sudo apt install -y valgrind`

### Local machine
With `make`, run `make run`. Without `make`, compile directly:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/*.c -o nqueens -lm
./nqueens
```

## Commands
| Command | Description |
|---|---|
| `make` | Build the program |
| `make run` | Build the program and open the interactive menu |
| `make test` | Build and run the tests |
| `make experiment` | Run the 400 planned runs and write them to `results/` |
| `make summary` | Calculate the summary tables from the raw results |
| `make memcheck` | Run the tests under valgrind |
| `make clean` | Remove build output |

## Interactive menu
Running `make run` or `./build/nqueens` without arguments opens the menu:

1. Genetic algorithm: enter all GA settings, including selection and mutation operators.
2. Random search: enter the board size, evaluation budget and random seed.
3. Exit.

Press Enter at any settings prompt to keep the displayed default (GA configuration A, N = 8, budget 20000, seed 42). Tournament size and elite count defaults adjust to smaller populations. Invalid input is rejected and the same prompt is shown again; an empty menu choice is invalid, while end-of-input exits without starting an incomplete run. Results are displayed using the existing console UI. The next menu choice starts with fresh defaults. Batch experiments remain a separate command-line mode.

## Sample inputs
The `samples/` folder holds ready answers for the menu. This command, for example, solves N = 8 with the default settings:

```bash
./build/nqueens < samples/ga_default.txt
```

[samples/README.md](samples/README.md) lists all files with their expected results.

## Batch experiments
`make experiment` runs the plan in [docs/experiment_plan.md](docs/experiment_plan.md). Other experiments are started with options, for example:

```bash
./build/nqueens experiment --sizes 8,16 --budgets 20000,200000 --methods ABR --runs 10 --seed 100 --out results/small.csv --no-log
```

| Option | Meaning | Default |
|---|---|---|
| `--sizes` | Board sizes, separated by commas | `4,8,16,32` |
| `--budgets` | Evaluations per run: one value for all sizes, or one per size | `2000,20000,200000,500000` |
| `--methods` | A, B, C, D (GA configurations) and R (random search) | `ABCDR` |
| `--runs` | Runs per method and board size | `20` |
| `--seed` | First seed; the runs use this seed, +1, +2 and so on | `1` |
| `--out` | CSV file with one row per run | `results/runs.csv` |
| `--log`, `--no-log` | CSV file with one row per generation, or none | `results/generations.csv` |

Existing output files are never overwritten.

## Results
The `results/` folder holds the main experiment: 5 methods, 4 board sizes and seeds 1 to 20.

| File | Content |
|---|---|
| `runs.csv` | Raw results, one row per run |
| `generations.csv` | Raw progress log, one row per generation |
| `environment.txt` | Date, commit, compiler and computer used for the runs |
| `summary.csv` | One row per board size and method, written by `make summary` |
| `convergence.csv` | Best conflict count at selected generations, written by `make summary` |

To repeat the experiment, choose other file names with `--out` and `--log`. The runs were repeated on two other computers: every column except `elapsed_ms` was identical.

## Supported settings
| Setting | Allowed values |
|---|---|
| Board size N | 1 to 100 (no solution exists for N = 2 and N = 3) |
| Population size | 2 to 10000 |
| Elite count | 0 to population size - 1 |
| Tournament size | 1 to population size |
| Crossover and mutation probability | 0 to 1 |
| Maximum generations, evaluation budget | at least 1 |

## Project structure
- `include/` – header files (`.h`)
- `src/` – source files (`.c`)
- `tests/` – tests
- `samples/` – sample input files with expected results
- `results/` – raw experiment results and summary tables
- `tools/` – Python script that calculates the summary tables
- `docs/` – [contributions](docs/contributions.md), [AI-use statement](docs/ai_use.md), [test cases](docs/test_cases.md), [report](docs/report.pdf)
