</details>

### Behavior on Release build (assertions disabled) — Silent Miscompilation and Infinite Hang

Without assertions enabled, `APInt::getSExtValue()` silently truncates `>64`-bit exponents to their low 64 bits and reinterprets bit 63 as a sign bit, producing three production Release manifestations from the same two lines (`ExpandOps.cpp:381-383`) — all exiting `0` and passing verification unless hanging:

1. **Silent wrong-code miscompilation (scalar & vector, `rc=0`, passes verification):**
   - `reproducer.mlir` (`18446744073709551592 : i81`, i.e., positive `2^64 - 24`) silently sign-extends the low 64 bits to `-24` and emits `1.0 / x^24` (`arith.divf` after squaring/multiplying).
   - `math.fpowi %x, (18446744073709551616 : i66)` (`x^(2^64)`) silently compiles to `arith.constant 1.000000e+00 : f32` (`x^0`).
   - `math.fpowi %x, (18446744073709551618 : i66)` (`x^(2^64 + 2)`) — both scalar `f32` and `vector<4xf32>` — silently compiles to `arith.mulf %arg0, %arg0` (`x^2`).
2. **Infinite hang / OOM on a positive `i65` exponent (`2^63`):**
   - `math.fpowi %x, (9223372036854775808 : i65)` (both scalar `f32` and `vector<4xf32>`) truncates `+2^63` to `INT64_MIN` (`-9223372036854775808`) on Release builds and hangs indefinitely (`TIMEOUT` / unbounded IR allocation) in `std::abs(INT64_MIN)`.
3. **Infinite hang / OOM on standard `i64` `INT64_MIN`:** `reproducer-i64-min.mlir` reproduces identically on both assertions-enabled and no-assertions Release builds (`TIMEOUT`).

## Your commitment regarding this effort

I do not currently plan to implement a fix. I plan to continue submitting additional validated issues from the same fuzzing campaign.

## Related issues / fuzzing campaign

- Related to closed [#237494](https://github.com/llvm/llvm-project/issues/237494) (PR [#237513](https://github.com/llvm/llvm-project/pull/237513)), which fixed the exact same two issues (`!exponent.isSignedIntN(64)` and `exponentValue == INT64_MIN` at `mlir/lib/Dialect/Math/Transforms/AlgebraicSimplification.cpp:160-184`) in `PowIStrengthReduction`, while `convertFPowIOp` in `mlir/lib/Dialect/Math/Transforms/ExpandOps.cpp:377-392` remained unguarded.
- Distinct from open [#235155](https://github.com/llvm/llvm-project/issues/235155) and [#236563](https://github.com/llvm/llvm-project/issues/236563), which concern dynamic-exponent `math.fpowi` lowering.

## AI Declaration

Yes. The original crash was discovered by a fuzzer. An LLM assisted with auditing `ExpandOps.cpp` and `AlgebraicSimplification.cpp`, reducing the reproducer, generating and executing scalar/vector/tensor wide-exponent and `i64` `INT64_MIN` test cases on commit c36f6a285c4cd8e95620936a75af475d04649089 (asserts and no-asserts builds) via shell tools, and drafting this report.

## Analysis and possible fix (optional)

<details>
<summary>AI-assisted analysis and additional affected combinations</summary>

**Source-based explanation:** `convertFPowIOp` (`mlir/lib/Dialect/Math/Transforms/ExpandOps.cpp:377-392`) extracts a constant integer exponent and immediately converts and negates it in `int64_t`:

