# Test cases

At least 15 cases are required, covering normal, boundary and invalid inputs.
Fill in "Actual" and "Status" only after running the test.

| ID | Module | Type | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T01 | validator | Normal | `[1, 3, 0, 2]`, N = 4 | Valid solution | Valid (A-VAL-01) | Pass |
| T02 | fitness | Normal | `[0, 1, 2, 3]`, N = 4 | 6 conflicts | 6 conflicts (A-FIT-02) | Pass |
| T03 | validator | Invalid | `[1, 1, 0, 2]`, N = 4 | Duplicate row | Duplicate row (A-VAL-03) | Pass |
| T04 | validator | Invalid | `[1, 4, 0, 2]`, N = 4 | Row out of range | Row out of range (A-VAL-04) | Pass |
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
