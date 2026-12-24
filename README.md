# nqueens-ga

CS3005 term project: a genetic algorithm solver and experimental analysis platform for the N-Queens problem, written in C.

## Requirements
- gcc (C11) and make
- Optional: valgrind (memory checks, Linux only)

## Getting started
### GitHub Codespaces (no installation)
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
| `make run` | Build and run the program |
| `make test` | Build and run the tests |
| `make memcheck` | Run the tests under valgrind |
| `make clean` | Remove build output |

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
- `results/` – raw experiment results
- `docs/` – [contributions](docs/contributions.md), [AI-use statement](docs/ai_use.md), [test cases](docs/test_cases.md), report
