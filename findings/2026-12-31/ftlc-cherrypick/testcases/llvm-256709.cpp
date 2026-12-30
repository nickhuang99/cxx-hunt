**Why `LoopIdiomRecognize` miscompiles this:**
- `optimizeCRCLoopUsingTableLookup` builds `Builder.CreateZExtOrTrunc(Builder.CreateShl(IV, 3, "iv.bits"), DataTy)` in the wrong order: `CreateShl(IV, 3)` runs at `IV`'s narrow bitwidth (`i3`) before `CreateZExtOrTrunc` widens it to `DataTy` (`i8`).
- Shifting an `i3` by `3` produces `poison` on iteration `0`, turning a well-defined CRC-8 computation into a `load` from `ptr poison`.

*(Note: distinct from https://github.com/llvm/llvm-project/issues/255193, which concerns missing `freeze` when the `CRC` or `data` inputs themselves are `poison`; here both `%crc_init` and `%data_init` are `noundef` concrete bytes, and `LoopIdiomRecognize` manufactures `poison` from its narrow `shl i3 %iv, 3`.)*

#### Concrete Trace (`%crc_init = 0, %data_init = 0`)

| Execution | `@src(0, 0)` | `@tgt(0, 0)` (`LoopIdiomRecognize` + `InstCombine`) |
| :--- | :--- | :--- |
| Iter `0..7` | Executes 8 bitwise CRC-8 steps (`%crc = 0`, `%data = 0`), **returns `0`** | **`shl i3 0, 3 = poison` -> `load ptr poison` -> `store i1 true, ptr poison` (immediate UB!)** |

### Root Cause in Code

In `llvm/lib/Transforms/Scalar/LoopIdiomRecognize.cpp` (`LoopIdiomRecognize::optimizeCRCLoopUsingTableLookup`, lines `1945-1961`), lines `1952-1953` emit `Builder.CreateShl(IV, 3, "iv.bits")` before `Builder.CreateZExtOrTrunc(..., DataTy)`. Whenever `IV` is `i3` (for an 8-iteration CRC loop), the shift amount `3` equals `IV`'s bitwidth and produces `poison` (and for `i4`/`i5` IVs on wider multi-byte CRCs, `shl` truncates upper bits before extending).

