AArch64 SVE SelectionDAG then fails to lower `<vscale x 128 x i1>` extraction in two ways depending on the source element width:

1. **Silent miscompilation (`i8` / `i16`):** `zext i1 %bit to i8`/`i16` spills the vector to the stack and loads a full byte via `ldrb w0, [sp]` **without masking bit 0 (`and w0, w0, #1`)**, returning `0..255` instead of `0..1`.
2. **Assertion failure / ICE (`i32` / `i64`):** `getHalfNumVectorElementsVT` asserts `EltCnt.isKnownEven() && "Splitting vector, but not in half!"` in `ValueTypes.h:502`.

Verified on:
- Trunk (`24.0.0git`, commit `d36834670e14525c1423c248d8f4b624b767b481`, 2026-12-27)
- LLVM 23.1.8
- LLVM 22.1.8

---

### Reproducer 1: Silent miscompilation (`i16` and `i8`)

