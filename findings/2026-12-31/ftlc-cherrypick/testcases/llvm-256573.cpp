**Reporter verification** — I confirm that I have run this reproducer myself

## Expected behaviour

`llvm-mc` should reject all eight instructions. The `q` suffix requests a 64-bit integer source, which these instructions can encode only in 64-bit mode. GNU as 2.46 rejects all eight with `--32`.

## Actual behaviour

`llvm-mc` accepts all eight instructions. Each mnemonic in the disassembly ends in `l`, indicating a 32-bit source. In the last four instructions, the displacement also changes from `8(%ecx)` to `0x4(%ecx)`.

