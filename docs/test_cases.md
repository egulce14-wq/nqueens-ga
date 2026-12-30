# Test cases

The cases cover normal, boundary and invalid inputs. `make test` runs them automatically, except for the three manual checks B-RES-01 to B-RES-03.

| ID | Module | Type | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T01 | validator | Normal | `[1, 3, 0, 2]`, N = 4 | Valid solution | Valid (A-VAL-01) | Pass |
| T02 | fitness | Normal | `[0, 1, 2, 3]`, N = 4 | 6 conflicts | 6 conflicts (A-FIT-02) | Pass |
| T03 | validator | Invalid | `[1, 1, 0, 2]`, N = 4 | Duplicate row | Duplicate row (A-VAL-03) | Pass |
| T04 | validator | Invalid | `[1, 4, 0, 2]`, N = 4 | Row out of range | Row out of range (A-VAL-04) | Pass |
| B-OX-01 | crossover | Normal | Hand-worked example, N = 8, segment 2..4 | `[1, 6, 2, 3, 4, 0, 7, 5]` | As expected | Pass |
| B-OX-02 | crossover | Boundary | Segment covers the whole board | Child equals first parent | As expected | Pass |
| B-OX-03 | crossover | Normal | 200 random pairs for each N = 1..32, probability 1 | All children are permutations | All valid | Pass |
| B-OX-04 | crossover | Normal | Same runs as B-OX-03 | Children marked NOT_EVALUATED | All reset | Pass |
| B-OX-05 | crossover | Boundary | Crossover probability 0 | Children are copies of the parents | All copied | Pass |
| B-OX-06 | crossover | Normal | Modify children after crossover | Parents unchanged | Unchanged | Pass |
| B-MUT-01 | mutation | Boundary | Mutation probability 0, both operators, 1000 boards | Board and conflicts unchanged | Unchanged | Pass |
| B-MUT-02 | mutation | Normal | Swap on 1000 random boards, N = 16 | Exactly two columns change | As expected | Pass |
| B-MUT-03 | mutation | Normal | Inversion on 1000 random boards, N = 16 | One segment is reversed | As expected | Pass |
| B-MUT-04 | mutation | Normal | Same boards, both operators | Permutation preserved | All valid | Pass |
| B-MUT-05 | mutation | Normal | Same boards, both operators | Conflicts set to NOT_EVALUATED | All reset | Pass |
| B-MUT-06 | mutation | Normal | Probability 0.10, 10000 offspring | Between 850 and 1150 mutations | Within range | Pass |
| B-MUT-07 | mutation | Boundary | N = 1, probability 1 | No change | No change | Pass |
| B-REP-01 | replacement | Invalid | Elite counts 0, 9, 10 and -1 for population size 10 | Accept 0 and 9, reject 10 and -1 | As expected | Pass |
| B-REP-02 | replacement | Boundary | Even and odd numbers of offspring | Parent count rounded up to even | As expected | Pass |
| B-REP-03 | replacement | Normal | Population sizes 1..12 with every valid elite count | Best individuals copied unchanged | All kept | Pass |
| B-REP-04 | replacement | Boundary | Same runs, odd and even sizes | Every slot holds a valid permutation | All valid | Pass |
| B-REP-05 | replacement | Normal | Same runs | Current generation unchanged, no shared memory | Unchanged | Pass |
| B-REP-06 | replacement | Boundary | Crossover and mutation probability 0 | Offspring are copies of the selected parents | All copied | Pass |
| B-REP-07 | replacement | Invalid | Same source and target, size mismatch, elite count equal to size | Reject each | All rejected | Pass |
| B-LOG-01 | logger | Normal | Conflicts 3, 1, 6, 1 | Best 1, average 2.75, worst 6 | As expected | Pass |
| B-LOG-02 | logger | Invalid | Population with an unevaluated member | Reject | Rejected | Pass |
| B-LOG-03 | logger | Boundary | One generation, largest 64-bit seed | Header and exact CSV row | As expected | Pass |
| B-LOG-04 | logger | Normal | Successful GA run | Exact CSV row with settings and board | As expected | Pass |
| B-LOG-05 | logger | Normal | Unsuccessful random-search run | solved = 0, GA-only columns empty | As expected | Pass |
| B-LOG-06 | logger | Invalid | Run that ended with an error | Missing best values left empty, not 0 | As expected | Pass |
| B-LOG-07 | logger | Normal | Header and four run rows | Same number of columns | All 19 columns | Pass |
| B-LOG-08 | logger | Invalid | Label with a comma, empty label | Reject both | Both rejected | Pass |
| B-LOG-09 | logger | Invalid | Output folder does not exist | Open and write fail safely | As expected | Pass |
| A-RNG-01 | rng | Normal | Same seed 0, 1000 integer and double draws | Sequences match | Matched | Pass |
| A-RNG-02 | rng | Normal | Bounds 2, 3, 32, INT_MAX; 1000 draws each | All integers in [0, bound) | All in range | Pass |
| A-RNG-03 | rng | Boundary | Bound 1, 1000 draws | All values 0 | All 0 | Pass |
| A-RNG-04 | rng | Normal | Seed 42, 10000 double draws | All values in [0, 1) | All in range | Pass |
| A-RNG-05 | rng | Boundary | Seed 0, 21 integer draws | Generator does not remain constant | Values varied | Pass |
| A-RNG-06 | rng | Normal | Seeds 42 and 43, 100 draws each | Sequences differ | Sequences differ | Pass |
| A-IND-01 | individual | Normal | Initialize N=32 | Identity permutation, NOT_EVALUATED | As expected | Pass |
| A-IND-02 | individual | Normal | 1000 shuffles N=32 | Valid permutation and reset conflicts each time | All valid and reset | Pass |
| A-IND-03 | individual | Normal | Same RNG seed 42 | Identical shuffled boards | Identical | Pass |
| A-IND-04 | individual | Normal | Copy, modify destination, self-copy | Independent arrays, conflicts copied, self-copy safe | As expected | Pass |
| A-IND-05 | individual | Boundary | N=1 | Board [0], valid permutation | As expected | Pass |
| A-IND-06 | individual | Invalid | Duplicate, negative and out-of-range rows | Reject each | All rejected | Pass |
| A-IND-07 | individual | Invalid | N=0, N=-1, copy mismatched sizes | Reject each | All rejected | Pass |
| A-IND-08 | individual | Boundary | Free twice | Reset structure, reject freed board | As expected | Pass |
| A-POP-01 | population | Normal | 25 members, N=16 | Correct size and valid initial boards | As expected | Pass |
| A-POP-02 | population | Normal | Modify one of 25 boards | Separate allocations and unchanged other board | As expected | Pass |
| A-POP-03 | population | Normal | Randomize 25 members | Valid permutations, reset conflicts and variation | As expected | Pass |
| A-POP-04 | population | Normal | Two populations, same seed 77 | Identical boards | Identical | Pass |
| A-POP-05 | population | Boundary | Size=1, N=1 | One member with board [0] | As expected | Pass |
| A-POP-06 | population | Invalid | Zero and negative size or N | Reject all and leave empty population | All rejected | Pass |
| A-POP-07 | population | Boundary | Free twice | Empty reset population | As expected | Pass |
| B-RS-01 | random_search | Normal | N = 4, seeds 1 to 20, budget 2000 | Every run solved and confirmed by the validator | All 20 solved | Pass |
| B-RS-02 | random_search | Boundary | N = 32, budget 500 | Stops after exactly 500 evaluations, not solved | As expected | Pass |
| B-RS-03 | random_search | Boundary | N = 2 and N = 3, budget 100 | Budget used up, reported as not solved | As expected | Pass |
| B-RS-04 | random_search | Boundary | N = 1 | Solved after one evaluation | As expected | Pass |
| B-RS-05 | random_search | Normal | N = 16, seed 99, run twice | Identical outcome, evaluations and board | Identical | Pass |
| B-RS-06 | random_search | Normal | Replay the same candidates independently | Stored best equals the smallest conflict count | Equal | Pass |
| B-RS-07 | random_search | Invalid | N = 0, N = -1, budget 0 | Reject each, no board | All rejected | Pass |
| B-UI-01 | ui | Normal | `[1, 3, 0, 2]` | Exact 4 x 4 drawing | As expected | Pass |
| B-UI-02 | ui | Boundary | N = 20 | Coordinate list instead of a drawing | As expected | Pass |
| B-UI-03 | ui | Normal | Solved run | Outcome, stop reason, conflicts, generations, evaluations, time, seed and board shown | All shown | Pass |
| B-UI-04 | ui | Normal | GA run | All GA settings shown | All shown | Pass |
| B-UI-05 | ui | Normal | Unsolved random search | "NOT SOLVED within the given limits", no GA settings | As expected | Pass |
| B-UI-06 | ui | Invalid | Run that ended with an error | Error shown, conflicts "not available", no board | As expected | Pass |
| B-UI-07 | ui | Boundary | Unsolved run with N = 3 | States that N = 2 and N = 3 have no solution | As expected | Pass |
| B-GA-01 | ga | Normal | N = 8, both selection methods with both mutation operators, seeds 1 to 5 | Every run solved and confirmed by the validator | All 20 solved | Pass |
| B-GA-02 | ga | Boundary | N = 32, budget 777, which ends in the middle of a generation | Stops after exactly 777 evaluations, not solved | As expected | Pass |
| B-GA-03 | ga | Boundary | N = 32, at most 3 generations | Stops after 3 generations, not solved | As expected | Pass |
| B-GA-04 | ga | Normal | N = 16, seed 99, run twice | Identical outcome, board and generation log | Identical | Pass |
| B-GA-05 | ga | Normal | Generation log of B-GA-04 | Generations in order, best conflict count never increases, last row matches the result | As expected | Pass |
| B-GA-06 | ga | Boundary | Crossover and mutation probability 0, 20 generations | Only the 100 starting boards are evaluated | 100 evaluations | Pass |
| B-GA-07 | ga | Boundary | Population sizes 2, 3 and 7 with every valid elite count | Every run ends with a consistent result | As expected | Pass |
| B-GA-08 | ga | Boundary | N = 1 | Solved after one evaluation | As expected | Pass |
| B-GA-09 | ga | Boundary | N = 2 and N = 3 | Reported as not solved | As expected | Pass |
| B-GA-10 | ga | Invalid | 13 invalid settings, for example N = 0, probability 1.5, elite count 100 of 100 | Reject each with a message | All 13 rejected | Pass |
| B-GA-11 | ga | Normal | Change only the selection method, then only the mutation operator | The generation log changes | Changed both times | Pass |
| B-GA-12 | ga | Invalid | Log file that was never opened | Run ends with an error | As expected | Pass |
| B-EXP-01 | experiment | Normal | N = 4 and 8, methods A, B, C, D and random, 3 seeds | 30 rows in the planned order, equal budgets per board size | As expected | Pass |
| B-EXP-02 | experiment | Normal | Boards saved in B-EXP-01, solved and unsolved | Recalculated conflicts match the file, solved boards pass the validator, unsolved runs used the whole budget | All 30 match | Pass |
| B-EXP-03 | experiment | Normal | Run the same experiment twice | Identical files except for the time column | Identical | Pass |
| B-EXP-04 | experiment | Normal | Generation log of B-EXP-01 | One log per GA run, none for random search | 24 GA runs logged | Pass |
| B-EXP-05 | experiment | Invalid | Output file already exists | Refuse to start, keep the old results | As expected | Pass |
| B-EXP-06 | experiment | Normal | Settings of A, B, C and D | B differs only in selection, C and D only in mutation probability | As expected | Pass |
| B-EXP-07 | experiment | Normal | Default plan | Same sizes, budgets, methods, runs and seeds as `docs/experiment_plan.md` | Same | Pass |
| B-EXP-08 | experiment | Normal | All options, sizes without budgets, one budget for two sizes | Plan filled in correctly | As expected | Pass |
| B-EXP-09 | experiment | Invalid | 22 invalid options, for example `4,,8`, `101`, method X, 0 runs | Reject each with a message | All rejected | Pass |
| B-EXP-10 | experiment | Invalid | Output folder does not exist | Report the error, leave no empty file | As expected | Pass |
| B-RES-01 | results (manual check) | Normal | The 400 main runs repeated on a second computer | Identical except for the time column | Identical | Pass |
| B-RES-02 | results (manual check) | Normal | Every row of `results/runs.csv` recalculated with a separate Python check | Valid permutations, same conflict counts, solved only with 0 conflicts, budgets respected | 400 of 400 correct | Pass |
| B-RES-03 | summary (manual check) | Normal | `summary.csv` and `convergence.csv` recalculated with pandas | Same values | No differences | Pass |
| A-FIT-01 | fitness | Normal | [1,3,0,2] | 0 conflicts | 0 | Pass |
| A-FIT-02 | fitness | Normal | Identity and reverse, N=4 | 6 conflicts each | 6 each | Pass |
| A-FIT-03 | fitness | Normal | [0,2,3,1] | 1 conflict | 1 | Pass |
| A-FIT-04 | fitness | Boundary | N=1 | 0 conflicts | 0 | Pass |
| A-FIT-05 | fitness | Normal | Identity, N=32 | 496 conflicts | 496 | Pass |
| A-FIT-06 | fitness | Invalid | NULL board or N=0 | NOT_EVALUATED | NOT_EVALUATED | Pass |
| A-FIT-07 | fitness | Normal | Evaluate identity then valid board | Conflicts 6 then 0; counter 1 then 2 | As expected | Pass |
| A-VAL-01 | validator | Normal | [1,3,0,2] | Valid solution | Valid | Pass |
| A-VAL-02 | validator | Normal | [0,4,7,5,2,6,1,3] | Valid solution | Valid | Pass |
| A-VAL-03 | validator | Invalid | [1,1,0,2] | Duplicate row | Duplicate row | Pass |
| A-VAL-04 | validator | Invalid | Negative or out-of-range row | ROW_OUT_OF_RANGE | As expected | Pass |
| A-VAL-05 | validator | Invalid | Identity and reverse N=4 | Diagonal conflict | Both rejected | Pass |
| A-VAL-06 | validator | Boundary | N=1, board [0] | Valid | Valid | Pass |
| A-VAL-07 | validator | Invalid | N=0, N=-1 or NULL board | INVALID_SIZE | All rejected | Pass |
| A-VAL-08 | validator | Boundary | All N=2 and N=3 permutations | Diagonal conflict | All rejected | Pass |
| A-VAL-09 | validator | Normal | Valid, duplicate and unknown result codes | Expected English messages | Matched | Pass |
| A-SEL-01 | selection | Normal | Conflicts 3, 0, 6, 1, 3 | Order 1, 3, 0, 4, 2: best to worst, ties by index | As expected | Pass |
| A-SEL-02 | selection | Boundary | Tournament size 1, 20000 draws from 5 individuals | Every individual chosen about 4000 times | Within 300 | Pass |
| A-SEL-03 | selection | Normal | Tournament size 3, 20000 draws | Best chosen about 9760 times, worst about 160 times | Within 300 | Pass |
| A-SEL-04 | selection | Boundary | Tournament size 200 | Best chosen every time | 20000 of 20000 | Pass |
| A-SEL-05 | selection | Normal | Rank-based choice, 20000 draws from 5 individuals | Probabilities 5/15, 4/15, 3/15, 2/15, 1/15 from best to worst | Within 300 | Pass |
| A-SEL-06 | selection | Normal | Same seed twice, 1000 draws with both methods | Identical choices | Identical | Pass |
| A-SEL-07 | selection | Normal | Population after all draws | Boards and conflicts unchanged | Unchanged | Pass |
| A-SEL-08 | selection | Boundary | Population of one | Index 0 with every method | As expected | Pass |
| A-MENU-01 | menu | Normal | Choose 3 | Exit without running a solver | As expected | Pass |
| A-MENU-02 | menu | Normal | Choose GA, press Enter at all 11 prompts | Defaults used and result shown | As expected | Pass |
| A-MENU-03 | menu | Boundary | N=1, population 2, rank, inversion, largest uint64 seed | Custom values used; dependent defaults adjusted | As expected | Pass |
| A-MENU-04 | menu | Normal | Random search, N=1, budget 5, seed 0 | Valid solution and no GA settings | As expected | Pass |
| A-MENU-05 | menu | Invalid | Letters, blank choice, out-of-range values, negative values, integer overflow | Retry until valid; run uses accepted values | As expected | Pass |
| A-MENU-06 | menu | Invalid | Invalid operator choices, tournament/elite settings, NaN, infinity and malformed probabilities | Retry affected prompt; valid settings used | As expected | Pass |
| A-MENU-07 | menu | Boundary | Empty input file | Exit normally without any run | As expected | Pass |
| A-MENU-08 | menu | Boundary | EOF at each GA and random-search settings prompt | Exit without running incomplete configuration | As expected | Pass |
| A-MENU-09 | menu | Invalid | 400-character line followed by valid inputs | Entire long line discarded; subsequent inputs accepted | As expected | Pass |
| A-MENU-10 | menu | Normal | Two random searches, then exit without final newline | Unsolved and solved outcomes displayed; exit normally | As expected | Pass |
