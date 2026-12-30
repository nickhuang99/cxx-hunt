**Why `IndVars` / `SCEVExpander` miscompiles this:**
- When `IncV` (`%inc1`) does **not** dominate `InsertPos`, `hoistIVInc` walks the entire `getIVIncOperand` chain back to the PHI and recomputes poison flags on every instruction in the chain.
- When `IncV` **already** dominates `InsertPos`, `hoistIVInc` returns early after calling `FixupPoisonFlags(IncV)` on the outermost instruction alone, leaving invalid `nsw`/`nuw` flags on intermediate steps like `%step1`.

*(Note: distinct from https://github.com/llvm/llvm-project/issues/252864 where `replaceCongruentIVInc` bailed out and `replaceCongruentIVs` ignored its return value, and distinct from https://github.com/llvm/llvm-project/issues/241954 / `PR #249323` on poison initial PHI values.)*

#### Concrete Trace (`%n = 4`)

| Iter | `%iv1` | `%step1 = add nsw %iv1, 125` | `@src`: Exit Branch (`%inc2 <u 4`) | `@tgt`: Exit Branch (`%inc1 <u 4`) |
| :--- | :--- | :--- | :--- | :--- |
| `0..2` | `0..2` | `125..127` (no signed wrap) | `1..3 <u 4` (`true`) | `1..3 <u 4` (`true`) |
| **`3` (4th iter)** | **`3`** | **`poison` (`3 + 125 = +128` overflows `i8`!)** | **`4 <u 4` (`false`) -> returns `4`** | **`br i1 poison` -> immediate UB!** |

### Root Cause in Code

In `llvm/lib/Transforms/Utils/ScalarEvolutionExpander.cpp` (`SCEVExpander::hoistIVInc`, lines `846-886`), lines `863-867` check `if (SE.DT.dominates(IncV, InsertPos))` and only run `FixupPoisonFlags(IncV)` on the top-level increment instruction, whereas lines `880-899` walk `getIVIncOperand` all the way back to the header `PHINode`.

