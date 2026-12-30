# 06-header-bit - header/bit

**判定：支持**

- **feature**：header/bit（P0476R2 / P0553R4）
- **page**：cppreference `en/cpp/header/bit.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/bit.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7ae4dfa9afd4 | `pop=4 0 16\nleading=31 32 trailing=3 3\nl1=1 r1=8\nrotl=3 rotr=2147483648\nbitswap=1065353216 1065353216\nceil=8 floor=4 pow2=1\nwidth=3 0 sizeof=8\nendian=1\nuint128=6` |
| clang | 0 | 0 | 7ae4dfa9afd4 | `pop=4 0 16\nleading=31 32 trailing=3 3\nl1=1 r1=8\nrotl=3 rotr=2147483648\nbitswap=1065353216 1065353216\nceil=8 floor=4 pow2=1\nwidth=3 0 sizeof=8\nendian=1\nuint128=6` |
| ftlc | 0 | 0 | 7ae4dfa9afd4 | `pop=4 0 16\nleading=31 32 trailing=3 3\nl1=1 r1=8\nrotl=3 rotr=2147483648\nbitswap=1065353216 1065353216\nceil=8 floor=4 pow2=1\nwidth=3 0 sizeof=8\nendian=1\nuint128=6` |
- **三方同输出**：true
- **备注**：<bit>: popcount/countl_zero/countr_zero/countl_one/countr_one, rotl/rotr, bit_cast (double/float/enum), bit_ceil/bit_floor/has_single_bit, bit_width, endian; constexpr static_asserts.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
