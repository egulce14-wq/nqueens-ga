# Test cases

At least 15 cases are required, covering normal, boundary and invalid inputs.
Fill in "Actual" and "Status" only after running the test.

| ID | Module | Type | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T01 | validator | Normal | `[1, 3, 0, 2]`, N = 4 | Valid solution | | Not run |
| T02 | fitness | Normal | `[0, 1, 2, 3]`, N = 4 | 6 conflicts | | Not run |
| T03 | validator | Invalid | `[1, 1, 0, 2]`, N = 4 | Duplicate row | | Not run |
| T04 | validator | Invalid | `[1, 4, 0, 2]`, N = 4 | Row out of range | | Not run |
