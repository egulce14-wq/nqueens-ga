# AI-use statement

Add a row whenever an AI tool contributes something. Only write checks that were really done.

| Date | Student | Tool | Purpose | How the output was verified or corrected |
|---|---|---|---|---|
| 2026-12-22 | B | Claude | Project plan, module split, repository skeleton (Makefile, README, folders), shared header design | Claude built the skeleton without warnings and compiled the headers; student review: _to be added_ |
| 2026-12-22 | A | ChatGPT | Inspected the repository and added the seven shared headers from the agreed guide; prepared a review branch and pull request | ChatGPT checked each header separately and together using GCC (C11, warnings as errors) and ran the skeleton build and test runner; no functional tests exist yet. Student review: pending. |
