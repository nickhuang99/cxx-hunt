**Why `Loads` / `LICM` miscompiles this:**
- `isDereferenceableAndAlignedPointer` sums constant GEP indices into a single signed `Offset` (`+8 + (-4) = +4`) and only checks `!Offset.isNegative()`, missing that `nuw` + `-4` poisons the pointer.
- `LICM` trusts that dereferenceability proof to use `%p_bad` as the promoted preheader load and exit store address, triggering immediate UB whenever `%c == true` originally skipped `do.store`.

*(Note: distinct from PR: https://github.com/llvm/llvm-project/pull/251315, which made LICM promote through `DereferenceablePtr` assuming any pointer accepted by `isDereferenceableAndAlignedPointer` is non-poison in the preheader; distinct from https://github.com/llvm/llvm-project/issues/255724 on `APInt` overflow across chained `INT64_MAX` GEPs; and distinct from https://github.com/llvm/llvm-project/issues/255949 on `AreEquivalentAddressValues`.)*

#### Concrete Trace (`%c = true`)

| Outer `%outer.iv` | `@src(true)` | `@tgt(true)` (`LICM`) |
| :--- | :--- | :--- |
| `0, 1, 2` | Skips `inner.ph` (`%is3 == false`) | Skips `inner.ph` (`%is3 == false`) |
| **`3` (4th iter)** | Enters `inner.ph`; `%c == true` skips `do.store` and loads `42` twice from `%p_good` (`sum = 84`) | **`inner.ph` executes `%p_bad.promoted = load i32, ptr poison` -> immediate UB!** |
| `4` | Skips `inner.ph`, **returns `84`** | *(already UB)* |

### Root Cause in Code

In `llvm/lib/Analysis/Loads.cpp` (`isDereferenceableAndAlignedPointer`, lines `97-117`), `GEP->accumulateConstantOffset(SQ.DL, Offset)` folds all constant GEP indices into one net signed byte offset without checking whether `GEP->hasNoUnsignedWrap()` (`nuw`) was violated by a negative index step along the way. `LICM` (`LICM.cpp:1825-1832`) records that GEP as `DereferenceablePtr` and emits speculative preheader loads and exit stores through it.

