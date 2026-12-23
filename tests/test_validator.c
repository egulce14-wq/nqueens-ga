#include <stdio.h>
#include <string.h>
#include "validator.h"

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

int test_validator(void)
{
    int failures = 0;
    const int solved[] = {1, 3, 0, 2};
    const int solved8[] = {0, 4, 7, 5, 2, 6, 1, 3};
    const int duplicate[] = {1, 1, 0, 2};
    const int range[] = {1, 4, 0, 2};
    const int negative[] = {1, -1, 0, 2};
    const int diag[] = {0, 1, 2, 3};
    const int reverse[] = {3, 2, 1, 0};
    const int one[] = {0};
    const int two[][2] = {{0, 1}, {1, 0}};
    const int three[][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2},
                           {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};

    failures += check(validate_solution(solved, 4) == VALID_SOLUTION,
                      "A-VAL-01: valid N=4");
    failures += check(validate_solution(solved8, 8) == VALID_SOLUTION,
                      "A-VAL-02: valid N=8");
    failures += check(validate_solution(duplicate, 4) == DUPLICATE_ROW,
                      "A-VAL-03: duplicate row");
    failures += check(validate_solution(range, 4) == ROW_OUT_OF_RANGE &&
                      validate_solution(negative, 4) == ROW_OUT_OF_RANGE,
                      "A-VAL-04: rows out of range");
    failures += check(validate_solution(diag, 4) == DIAGONAL_CONFLICT &&
                      validate_solution(reverse, 4) == DIAGONAL_CONFLICT,
                      "A-VAL-05: both diagonal directions");
    failures += check(validate_solution(one, 1) == VALID_SOLUTION,
                      "A-VAL-06: N=1");
    failures += check(validate_solution(one, 0) == INVALID_SIZE &&
                      validate_solution(one, -1) == INVALID_SIZE &&
                      validate_solution(NULL, 4) == INVALID_SIZE,
                      "A-VAL-07: invalid arguments");

    int impossible = 1;
    for (int i = 0; i < 2; ++i) {
        impossible = impossible && validate_solution(two[i], 2) == DIAGONAL_CONFLICT;
    }
    for (int i = 0; i < 6; ++i) {
        impossible = impossible && validate_solution(three[i], 3) == DIAGONAL_CONFLICT;
    }
    failures += check(impossible, "A-VAL-08: all N=2 and N=3 permutations");
    failures += check(strcmp(validation_message(VALID_SOLUTION), "Valid solution") == 0 &&
                      strcmp(validation_message(DUPLICATE_ROW), "Duplicate row") == 0 &&
                      strcmp(validation_message((ValidationResult)99),
                             "Unknown validation result") == 0,
                      "A-VAL-09: result messages");
    return failures;
}
