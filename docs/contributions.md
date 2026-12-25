# Contribution table

- Student A: Yağmur Durmuş (GitHub: `yagmurdurmus`)
- Student B: Elif Gülce (GitHub: `egulce14-wq`)

Fill in "Evidence" with the pull request, source files and tests when a module is merged.

| Task or module | Main contributor | Reviewer | Evidence |
|---|---|---|---|
| Shared headers (`include/`) | Student A | Student B | |
| `rng` | Student A | Student B | |
| `individual`, `population` | Student A | Student B | |
| `fitness` | Student A | Student B | `src/fitness.c`, `tests/test_fitness.c` |
| `validator` | Student A | Student B | `src/validator.c`, `tests/test_validator.c` |
| `selection` | Student A | Student B | `src/selection.c`, `tests/test_selection.c` |
| `crossover` | Student B | Student A | `src/crossover.c`, `tests/test_crossover.c` |
| `mutation` | Student B | Student A | `src/mutation.c`, `tests/test_mutation.c` |
| `replacement` | Student B | Student A | `src/replacement.c`, `tests/test_replacement.c` |
| `logger` | Student B | Student A | `src/logger.c`, `tests/test_logger.c` |
| `experiment` | Student B | Student A | `src/experiment.c`, `tests/test_experiment.c` |
| `random_search` | Student B | Student A | `src/random_search.c`, `tests/test_random_search.c` |
| `ga` | Student B | Student A | `src/ga.c`, `tests/test_ga.c` |
| `ui` (result display) | Student B | Student A | `src/ui.c`, `tests/test_ui.c` |
| `menu`, `main` integration | Student A (menu), Student B (batch entry point) | Student B (menu review pending) | `include/menu.h`, `src/menu.c`, `src/main.c`, `tests/test_menu.c` |
| Experiment plan and the 400 main runs | Student B | Student A | `docs/experiment_plan.md`, `results/` |
| Analysis of the results | Both | Both | `tools/summarize.py`, `results/summary.csv` |
| Report and video | Both | Both | |
