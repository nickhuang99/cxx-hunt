**Why `LoopFlatten` miscompiles this:**
- `checkOuterInductionPhiUsers` ensures every direct user of `%i` is in `ValidOuterPHIUses` (`%mul`), and `matchLinearIVUser` checks `%mul` has a single user (`%row`).
- Nothing checks that the intermediate `%row` GEP is only used by `%elem`, so any additional load/store through `%row` stays un-rewritten while `%i` is widened by a factor of `M`!

*(Note: distinct from `#231387` / `PR #231610` on mismatched GEP element types, `#253706` on `CheckGEP` overflow guards, and `#256305` on outer `freeze` duplication.)*

#### Concrete Trace (`A = [10, 20, 30, 40]`, `N = 2, M = 2`)

| Step | `@src` (`(i, j)` pairs) | `@tgt` (`LoopFlatten`, `%i` in `0..3`) |
| :--- | :--- | :--- |
| `0` | `(0, 0)`: `A[0] + A[0] = 20` | `i = 0`: `A[0] + A[0] = 20` |
| `1` | `(0, 1)`: `A[1] + A[0] = 30` | `i = 1`: `A[1] + A[2] = 50` (already reads wrong row `A[2]`!) |
| **`2`** | `(1, 0)`: `A[2] + A[2] = 60` (then `(1, 1)`: `70` -> **returns `180`**) | **`i = 2`: `%row = &A[4]` -> `%v.head = load i32, ptr &A[4]` -> out-of-bounds UB!** |

### Root Cause in Code

In `llvm/lib/Transforms/Scalar/LoopFlatten.cpp` (`matchLinearIVUser`, lines `201-242`), `IsGEP` matches `U = gep(InnerGEP, InnerInductionPHI)` where `InnerGEP = gep(Base, MatchedMul)`. Lines `215-220` enforce a single live user on `MatchedMul`, **but omit the same single-user check on `InnerGEP` (`U->getOperand(0)`)**.

