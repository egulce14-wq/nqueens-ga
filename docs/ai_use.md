# AI-use statement

Add a row whenever an AI tool contributes something. Only write checks that were really done.

| Date | Student | Tool | Purpose | How the output was verified or corrected |
|---|---|---|---|---|
| 2026-12-22 | B | Claude | Project plan, module split, repository skeleton (Makefile, README, folders), shared header design | Claude built the skeleton without warnings and compiled the headers; student review: _to be added_ |
| 2026-12-22 to 2026-12-23 | B | Claude | Wrote the order crossover and mutation modules (swap, inversion) and 13 tests | Claude compiled with warnings enabled and ran the tests and valgrind without errors; student review: _to be added_ |
| 2026-12-23 | B | Claude | Wrote the generational replacement module with elitism and 7 tests | Claude compiled with warnings enabled and ran the tests and valgrind without errors; student review: _to be added_ |
| 2026-12-23 | B | Claude | Wrote the CSV logger for generations and runs, and 9 tests | Claude compiled with warnings enabled and ran the tests and valgrind without errors; student review: _to be added_ |
| 2026-12-24 | B | Claude | Wrote the random-search baseline, the console result display and 13 tests | Claude compiled with warnings enabled and ran the tests and valgrind without errors; student review: _to be added_ |
| 2026-12-24 | B | Claude | Wrote the main genetic algorithm loop, the settings check and 12 tests; added a message for N = 2 and N = 3 to the result display | Claude compared it with a separate prototype on 120 runs (identical results), inserted 10 deliberate errors (all caught by the tests) and ran valgrind without errors, using a temporary selection file; student review: _to be added_ |
| 2026-12-24 | B | Claude | Wrote the batch experiment mode with its command-line options and 10 tests | Claude made a trial of all 400 runs with the temporary selection file (not used as results), inserted deliberate errors that the tests caught and ran valgrind without errors; student review: _to be added_ |
| 2026-12-22 | A | ChatGPT | Inspected the repository and added the seven shared headers from the agreed guide; prepared a review branch and pull request | ChatGPT checked each header separately and together using GCC (C11, warnings as errors) and ran the skeleton build and test runner; no functional tests exist yet. Student review: pending. |
| 2026-12-22 | A | ChatGPT | Implemented SplitMix64 RNG with unbiased bounded integers and 53-bit double conversion; added six RNG tests | ChatGPT built with GCC C11 and warnings as errors, ran all six tests twice including UBSan (zero failures). Student review: pending. |
| 2026-12-22 | A | ChatGPT | Implemented individual allocation, deep copy, Fisher-Yates shuffle, permutation validation and eight tests | GCC C11 with warnings as errors; all 14 current tests passed. ASan and UBSan checks passed with leak detection disabled because LeakSanitizer is unsupported in the test environment. Valgrind and student review pending. |
| 2026-12-22 | A | ChatGPT | Implemented population allocation, randomization, cleanup, and seven tests | GCC C11 with warnings as errors; all 21 current tests passed, including ASan and UBSan with leak detection disabled. Valgrind and Student A review pending for this module. |
| 2026-12-23 | A | ChatGPT | Implemented diagonal conflict counting and evaluation counter with seven tests | GCC C11 with warnings as errors: all 28 current tests passed. Student A review pending. |
| 2026-12-23 | A | ChatGPT | Implemented independent validator and status messages; added nine tests | GCC C11 with warnings as errors: all 37 tests passed, including ASan and UBSan with leak detection disabled; allocation failure injection and Valgrind pending. Student A review pending. |
