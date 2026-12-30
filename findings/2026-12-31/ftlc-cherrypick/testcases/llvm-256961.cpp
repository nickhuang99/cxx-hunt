`bf16` and `--convert-gpu-to-nvvm` use the same pattern and emit the same double-rounding sequence. I have run and verified this reproducer myself.

## Expected behaviour

`math.fma` rounds once. NVPTX has `fma.rn.f16` (on `sm_53+`) and `fma.rn.bf16` (on `sm_80+`), and `llvm.fma.f16` / `llvm.fma.bf16` preserve single rounding on every target (including software lowering since `#171904`).

## Actual behaviour

The operands are extended to `f32`, `__nv_fmaf` rounds to `f32`, and `fptrunc` rounds a second time:

