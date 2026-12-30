# Contribution table

- Student A: Yağmur Durmuş (GitHub: `yagmurdurmus`)
- Student B: Elif Gülce (GitHub: `egulce14-wq`)

PR numbers are the pull requests of this repository. How AI tools were used for each part is listed in the [AI-use statement](ai_use.md).

| Task or module | Main contributor | Reviewer | Evidence |
|---|---|---|---|
| Shared headers (`include/`) | Student A | Student B | `include/`, PR #1 |
| `rng` | Student A | Student B | `src/rng.c`, `tests/test_rng.c`, PR #2 |
| `individual`, `population` | Student A | Student B | `src/individual.c`, `src/population.c`, `tests/test_individual.c`, `tests/test_population.c`, PR #3 and #5 |
| `fitness` | Student A | Student B | `src/fitness.c`, `tests/test_fitness.c`, PR #9 |
| `validator` | Student A | Student B | `src/validator.c`, `tests/test_validator.c`, PR #9 |
| `selection` | Student A | Student B | `src/selection.c`, `tests/test_selection.c`, PR #9 |
| `crossover` | Student B | Student A | `src/crossover.c`, `tests/test_crossover.c`, PR #4 |
| `mutation` | Student B | Student A | `src/mutation.c`, `tests/test_mutation.c`, PR #4 |
| `replacement` | Student B | Student A | `src/replacement.c`, `tests/test_replacement.c`, PR #6 |
| `logger` | Student B | Student A | `src/logger.c`, `tests/test_logger.c`, PR #8 |
| `experiment` | Student B | Student A | `src/experiment.c`, `tests/test_experiment.c`, PR #10 |
| `random_search` | Student B | Student A | `src/random_search.c`, `tests/test_random_search.c`, PR #10 |
| `ga` | Student B | Student A | `src/ga.c`, `tests/test_ga.c`, PR #10 |
| `ui` (result display) | Student B | Student A | `src/ui.c`, `tests/test_ui.c`, PR #10 |
| `menu`, `main` integration | Student A (menu), Student B (batch entry point) | Student B (menu), Student A (batch entry point) | `src/menu.c`, `src/main.c`, `tests/test_menu.c`, PR #10 and #12 |
| Experiment plan and the 400 main runs | Student B | Student A | `docs/experiment_plan.md`, `results/`, PR #7 and #11 |
| Analysis of the results | Both | Both | `tools/summarize.py`, `results/summary.csv`, PR #11 |
| Sample input files | Student B | Student A | `samples/` |
| Report and video | Both | Both | Technical report, demonstration video |
