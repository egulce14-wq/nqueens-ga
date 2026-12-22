# Test cases

At least 15 cases are required, covering normal, boundary and invalid inputs.
Fill in "Actual" and "Status" only after running the test.

| ID | Module | Type | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T01 | validator | Normal | `[1, 3, 0, 2]`, N = 4 | Valid solution | | Not run |
| T02 | fitness | Normal | `[0, 1, 2, 3]`, N = 4 | 6 conflicts | | Not run |
| T03 | validator | Invalid | `[1, 1, 0, 2]`, N = 4 | Duplicate row | | Not run |
| T04 | validator | Invalid | `[1, 4, 0, 2]`, N = 4 | Row out of range | | Not run |
| A-RNG-01 | rng | Normal | Same seed 0, 1000 integer and double draws | Sequences match | Matched | Pass |
| A-RNG-02 | rng | Normal | Bounds 2, 3, 32, INT_MAX; 1000 draws each | All integers in [0, bound) | All in range | Pass |
| A-RNG-03 | rng | Boundary | Bound 1, 1000 draws | All values 0 | All 0 | Pass |
| A-RNG-04 | rng | Normal | Seed 42, 10000 double draws | All values in [0, 1) | All in range | Pass |
| A-RNG-05 | rng | Boundary | Seed 0, 21 integer draws | Generator does not remain constant | Values varied | Pass |
| A-RNG-06 | rng | Normal | Seeds 42 and 43, 100 draws each | Sequences differ | Sequences differ | Pass |
