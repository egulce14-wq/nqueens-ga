#include "validator.h"
#include <stdint.h>
#include <stdlib.h>

ValidationResult validate_solution(const int *board, int n)
{
    if (board == NULL || n <= 0) {
        return INVALID_SIZE;
    }
    /* Once aralik, sonra tekrar ve capraz cakisma kontrolu. */
    for (int i = 0; i < n; ++i) {
        if (board[i] < 0 || board[i] >= n) {
            return ROW_OUT_OF_RANGE;
        }
    }
    unsigned char *seen = calloc((size_t)n, sizeof *seen);
    if (seen == NULL) {
        return VALIDATOR_NO_MEMORY;
    }
    for (int i = 0; i < n; ++i) {
        if (seen[board[i]]) {
            free(seen);
            return DUPLICATE_ROW;
        }
        seen[board[i]] = 1;
    }
    free(seen);

    /* Fitness degerini kullanmadan iki capraz yonu dogrudan kontrol et. */
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if ((int64_t)board[i] + i == (int64_t)board[j] + j ||
                (int64_t)board[i] - i == (int64_t)board[j] - j) {
                return DIAGONAL_CONFLICT;
            }
        }
    }
    return VALID_SOLUTION;
}

const char *validation_message(ValidationResult result)
{
    switch (result) {
        case VALID_SOLUTION: return "Valid solution";
        case INVALID_SIZE: return "Invalid board size or missing board";
        case ROW_OUT_OF_RANGE: return "Row out of range";
        case DUPLICATE_ROW: return "Duplicate row";
        case DIAGONAL_CONFLICT: return "Diagonal conflict";
        case VALIDATOR_NO_MEMORY: return "Validator memory allocation failed";
        default: return "Unknown validation result";
    }
}
