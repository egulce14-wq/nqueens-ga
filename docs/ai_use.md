# AI-use statement

Add a row whenever an AI tool contributes something. Only write checks that were really done.

| Date | Student | Tool | Purpose | How the output was verified or corrected |
|---|---|---|---|---|
| 2026-12-22 | B | Claude | Project plan, module split, repository skeleton (Makefile, README, folders), shared header design | Claude built the skeleton without warnings and compiled the headers; student review: _to be added_ |
| 2026-12-22 to 2026-12-23 | B | Claude | Wrote the order crossover and mutation modules (swap, inversion) and 13 tests | Claude compiled with warnings enabled and ran the tests and valgrind without errors; student review: _to be added_ |
| 2026-12-23 | B | Claude | Wrote the generational replacement module with elitism and 7 tests | Claude compiled with warnings enabled and ran the tests and valgrind without errors; student review: _to be added_ |
| 2026-12-23 | B | Claude | Wrote the CSV logger for generations and runs, and 9 tests | Claude compiled with warnings enabled and ran the tests and valgrind without errors; student review: _to be added_ |
| 2026-12-22 | A | ChatGPT | Inspected the repository and added the seven shared headers from the agreed guide; prepared a review branch and pull request | ChatGPT checked each header separately and together using GCC (C11, warnings as errors) and ran the skeleton build and test runner; no functional tests exist yet. Student review: pending. |
| 2026-12-22 | A | ChatGPT | Implemented SplitMix64 RNG with unbiased bounded integers and 53-bit double conversion; added six RNG tests | ChatGPT built with GCC C11 and warnings as errors, ran all six tests twice including UBSan (zero failures). Student review: pending. |
| 2026-12-22 | A | ChatGPT | Implemented individual allocation, deep copy, Fisher-Yates shuffle, permutation validation and eight tests | GCC C11 with warnings as errors; all 14 current tests passed. ASan and UBSan checks passed with leak detection disabled because LeakSanitizer is unsupported in the test environment. Valgrind and student review pending. |
| 2026-12-22 | A | ChatGPT | Implemented population allocation, randomization, cleanup, and seven tests | GCC C11 with warnings as errors; all 21 current tests passed, including ASan and UBSan with leak detection disabled. Valgrind and Student A review pending for this module. |
| 2026-12-23 | A | ChatGPT | Implemented diagonal conflict counting and evaluation counter with seven tests | GCC C11 with warnings as errors: all 28 current tests passed. Student A review pending. |
| 2026-12-23 | A | ChatGPT | Implemented independent validator and status messages; added nine tests | GCC C11 with warnings as errors: all 37 tests passed, including ASan and UBSan with leak detection disabled; allocation failure injection and Valgrind pending. Student A review pending. |
| 2026-12-24 | A | Claude | Wrote the tournament and rank-based selection module and eight tests; prepared in Student B's Claude session and added by Student A | Claude compiled with warnings enabled and ran all tests and valgrind without errors; student review: _to be added_ |
| 2026-12-24 | A | ChatGPT | Integrated the existing Fitness and Validator branches with current main, applied Claude's Selection patch, and reviewed PRs #7 and #8 | The combined project passed all 74 tests with make test and GCC warnings as errors plus ASan/UBSan (leak detection disabled). Selection code was reviewed against the GA population limit of 10000. PR #8 also passed 50 tests; Valgrind was unavailable here. Student A personal review pending. |
