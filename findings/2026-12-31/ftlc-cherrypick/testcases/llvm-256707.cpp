**Why `VectorCombine` miscompiles this:**
- `VectorCombine` assumes `Builder.CreateBinOp` created a fresh vector instruction whose unused lanes will be discarded by `extractelement`, so copying flags like `disjoint`, `nsw`, `nuw`, or `exact` would be harmless.
- When `CreateBinOp` simplifies to an already-existing instruction `%v0`, `copyIRFlags` mutates `%v0` globally for all of its users, poisoning lane `0` (`1 | 3` shares bit `0`).

*(Note: distinct from PR: https://github.com/llvm/llvm-project/pull/199873, which concerns copying `disjoint` across `trunc` in `foldBitOpOfCastops` / `foldBitOpOfCastConstant`.)*

#### Concrete Trace (`%n = 4`)

| Iter `%iv` | `%x`, `%mask` | `@src`: `%v0 = or %x, %mask` | `@tgt`: `%v0 = or disjoint %x, %mask` | `@src` Result | `@tgt` Result |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `0..2` | `<0,0,0,0>`, `<0,0,0,0>` | `<0, 0, 0, 0>` | `<0, 0, 0, 0>` | `acc = 0` | `acc = 0` |
| **`3` (4th iter)** | **`<1,0,0,0>`, `<3,0,0,0>`** | **`<3, 0, 0, 0>` (`%lane0 = 3`)** | **`<poison, 0, 0, 0>` (bit `0` overlaps!)** | **Returns `3`** | **Returns `poison`!** |

### Root Cause in Code

In `llvm/lib/Transforms/Vectorize/VectorCombine.cpp` (`VectorCombine::foldExtExtBinop`, lines `661-677`), `Builder.CreateBinOp` uses `TargetFolder` (`InstSimplify`), which folds idempotent or identity operations such as `or %v0, %v0` directly to the existing operand `Instruction *` (`V0`). Line `673` checks only `dyn_cast<Instruction>(VecBO)` without verifying that `VecBO` is a newly created instruction, so `VecBOInst->copyIRFlags(&I)` at line `674` mutates `V0` in place.

