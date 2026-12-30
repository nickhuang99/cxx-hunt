This masks `%x` to 63 bits, reverses all 64, and returns that. The result should be shifted right by 1: `rev(1)` returns `0x8000000000000000` instead of `0x4000000000000000`.

