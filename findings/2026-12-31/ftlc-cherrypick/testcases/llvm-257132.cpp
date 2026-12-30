The same silent deletion also happens for `min_val(9223372036854775808 : ui64) max_val(18446744073709551615 : ui64)` (where `min_val = 2^63` wraps to `INT64_MIN <= 0` and `max_val = 2^64 - 1` wraps to `-1 >= -1`).

Executable reproducer (`clamp-ui64-exec.mlir`):
