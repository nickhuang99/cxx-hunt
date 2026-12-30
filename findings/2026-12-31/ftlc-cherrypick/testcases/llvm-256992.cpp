Compiler Explorer (trunk): https://godbolt.org/z/ebh8eqK5d

I have run and verified this reproducer myself.

## Expected behaviour

When `--arith-emulate-wide-int=widest-int-supported=64` lowers `i128` `arith.uitofp` / `arith.sitofp` as `uitofp(lo) + uitofp(hi) * 2^64`, the high-limb multiplier should be `2^64` (`1.8446744073709552e+19`), not `1.0`. (Note: this is unrelated to the source comment about minor rounding-precision loss in emulated conversions; here `2^64` evaluates to `1.0`. The default `widest-int-supported=32` setting is not affected because `int64_t(1) << 32` does not overflow.)

## Actual behaviour

The pass computes `int64_t(1) << 64` (C++ undefined behavior), which evaluates to `1` on both Linux x86_64 (Compiler Explorer trunk) and macOS arm64 (LLVM 23.1.8), so the high limb is multiplied by `1.0`:

