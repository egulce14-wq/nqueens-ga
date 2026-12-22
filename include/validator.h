#ifndef VALIDATOR_H
#define VALIDATOR_H

typedef enum {
    VALID_SOLUTION,
    INVALID_SIZE,
    ROW_OUT_OF_RANGE,
    DUPLICATE_ROW,
    DIAGONAL_CONFLICT,
    VALIDATOR_NO_MEMORY
} ValidationResult;

/* Kayitli conflicts degerine guvenmez, diziyi bastan kontrol eder. */
ValidationResult validate_solution(const int *board, int n);
const char *validation_message(ValidationResult result);
#endif
