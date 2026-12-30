**Why `NewGVN` miscompiles this:**
- During value numbering, `NewGVN` replaces operands with their congruence-class leader (`%t1`) before intersecting IR flags across all members of that congruence class.
- `simplifyCastInst` inspects `%t1`'s unpatched `nuw` flag and folds `zext(trunc %x)` to `%x`. Later, when `NewGVN` cleans up dead instructions, `%t2` has no remaining uses and `%t1` loses `nuw` — too late to undo the bogus fold on `%z`!

*(Note: distinct from https://github.com/llvm/llvm-project/issues/255756  on cross-opcode `andIRFlags` in `patchReplacementInstruction` and https://github.com/llvm/llvm-project/issues/255831 on `PHIOfOps`.)*

#### Concrete Trace (`%x = 256`)

| Iter `%iv` | Path Taken | `@src(256)` `%step` | `@tgt(256)` (`NewGVN`) `%step` |
| :--- | :--- | :--- | :--- |
| `0, 1, 2` | `loop -> latch` | `1` (`acc = 3`) | `1` (`acc = 3`) |
| **`3` (4th iter)** | `trigger -> after` (`%x != 0`) | **`zext(trunc(256)) = 0` -> returns `3`** | **`zext(%x) = 256` -> returns `259`!** |

### Root Cause in Code

In `llvm/lib/Transforms/Scalar/NewGVN.cpp`, `setBasicExpressionInfo` (lines `1050-1070`) canonicalizes every operand to `lookupOperandLeader(O)` without stripping poison-generating flags (`nuw`/`nsw`) that do not hold across the entire congruence class, and `createExpression` (lines `1199-1203`) passes that leader `Instruction *` directly to `simplifyCastInst`.

