#include <stdio.h>
#include <string.h>
#include "menu.h"

static char output[32768];

static int check(int condition, const char *name)
{
    printf("%s: %s\n", name, condition ? "PASS" : "FAIL");
    return condition ? 0 : 1;
}

/* Gercek terminal yerine gecici dosyalardan girdi ve cikti kullan. */
static int run_input(const char *input)
{
    FILE *in = tmpfile(), *out = tmpfile();
    if (in == NULL || out == NULL) {
        if (in != NULL)
            fclose(in);
        if (out != NULL)
            fclose(out);
        return 0;
    }
    output[0] = '\0';
    int ok = fputs(input, in) >= 0;
    rewind(in);
    if (ok)
        ok = menu_run(in, out) == 0;
    rewind(out);
    size_t length = fread(output, 1, sizeof output - 1, out);
    output[length] = '\0';
    ok = ok && !ferror(out) && feof(out);
    fclose(in);
    fclose(out);
    return ok;
}

static int has(const char *part)
{
    return strstr(output, part) != NULL;
}

int test_menu(void)
{
    int failures = 0;
    int ok = run_input("3\n");
    failures += check(ok && has("1) Genetic algorithm") &&
                      has("2) Random search") && has("Goodbye.") &&
                      !has("Result:"), "A-MENU-01: exit");

    ok = run_input("1\n" "\n\n\n\n\n\n\n\n\n\n\n" "3\n");
    failures += check(ok && has("--- Genetic algorithm ---") &&
                      has("Board size:      8") && has("Population size: 100") &&
                      has("Max generations: 10000") && has("of at most 20000") &&
                      has("Random seed:     42") && has("tournament (size 3)") &&
                      has("swap, probability 0.10") && has("probability 0.90") &&
                      has("Elite count:     2") && has("Goodbye."),
                      "A-MENU-02: all GA defaults");

    ok = run_input("1\n1\n2\n7\n11\n2\n\n0.25\n2\n0.3\n\n"
                   "18446744073709551615\n3\n");
    failures += check(ok && has("SOLVED (confirmed by the validator)") &&
                      has("Board size:      1") && has("Population size: 2") &&
                      has("Max generations: 7") && has("1 of at most 11") &&
                      has("Selection:       rank") && has("probability 0.25") &&
                      has("inversion, probability 0.30") && has("Elite count:     1") &&
                      has("Random seed:     18446744073709551615") &&
                      has("Tournament size (used for tournament selection) [2]"),
                      "A-MENU-03: custom GA and adjusted defaults");

    ok = run_input("2\n1\n5\n0\n3\n");
    failures += check(ok && has("--- Random search ---") &&
                      has("SOLVED (confirmed by the validator)") &&
                      has("1 of at most 5") && has("Random seed:     0") &&
                      !has("Population size:"), "A-MENU-04: random search");

    ok = run_input("letters\n9\n\n2\n-1\n101\n999999999999999999999\n"
                   "1\n0\n5junk\n5\n-1\n18446744073709551616\n0\n3\n");
    failures += check(ok && has("Invalid input.") && has("--- Random search ---") &&
                      has("Board size:      1") && has("1 of at most 5") &&
                      has("Random seed:     0"), "A-MENU-05: invalid integers and overflow");

    ok = run_input("1\n1\n2\n1\n5\n3\n1\n3\n2\nnan\ninf\n1.01\n"
                   "0.5\n0\n1\n-0.1\n0.25x\n0.25\n2\n1\n0\n3\n");
    failures += check(ok && has("Invalid input.") &&
                      has("Enter a probability from 0 to 1.") &&
                      has("tournament (size 2)") && has("probability 0.50") &&
                      has("swap, probability 0.25") && has("Elite count:     1"),
                      "A-MENU-06: invalid probabilities and dependent limits");

    ok = run_input("");
    failures += check(ok && has("Goodbye.") && !has("Result:"),
                      "A-MENU-07: EOF at menu");

    int all_eof = 1;
    char partial[32] = "1\n";
    for (int i = 0; i < 11; i++) {
        all_eof = all_eof && run_input(partial) && has("Goodbye.") && !has("Result:");
        strcat(partial, "\n");
    }
    all_eof = all_eof && run_input("2\n") && !has("Result:") &&
              run_input("2\n1\n") && !has("Result:") &&
              run_input("2\n1\n5\n") && !has("Result:");
    failures += check(all_eof, "A-MENU-08: EOF during every settings prompt");

    char long_input[512];
    memset(long_input, '9', 400);
    strcpy(long_input + 400, "\n2\n1\n1\n42\n3\n");
    ok = run_input(long_input);
    failures += check(ok && has("Invalid input.") && has("1 of at most 1"),
                      "A-MENU-09: overlong line is discarded");

    ok = run_input("2\n2\n5\n42\n2\n1\n5\n42\n3");
    failures += check(ok && has("NOT SOLVED") &&
                      has("no solution exists for N = 2 and N = 3") &&
                      has("SOLVED (confirmed by the validator)") && has("Goodbye."),
                      "A-MENU-10: repeat runs and final line without newline");
    return failures;
}
