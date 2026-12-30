- **Counterexample (`%v = 0, %stop = true`):** `@src(0, true)` exits in `%header` and returns **`42`**; after `constraint-elimination`, `%is_zero` is folded to `false` and `@src(0, true)` returns **`7`**.

### Root Cause in Code

In `llvm/lib/Transforms/Scalar/ConstraintElimination.cpp` (`ConstraintInfo::getConstraintForSolving`, lines `1097-1107`, and `State::addInfoForInductions`, lines `1530-1538` on `main`):

