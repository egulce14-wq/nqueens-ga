# nqueens-ga

CS3005 term project: a genetic algorithm solver and experimental analysis platform for the N-Queens problem, written in C.

## Requirements
- gcc (C11) and make
- Optional: valgrind (memory checks, Linux/WSL)

## Commands
| Command | Description |
|---|---|
| `make` | Build the program |
| `make run` | Build and run the program |
| `make test` | Build and run the tests |
| `make memcheck` | Run the tests under valgrind |
| `make clean` | Remove build output |

## Project structure
- `include/` – header files (`.h`)
- `src/` – source files (`.c`)
- `tests/` – tests
- `results/` – raw experiment results
- `docs/` – report, test document, contribution table
