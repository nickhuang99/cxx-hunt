# p0556r3-bitops — 支持

**feature**：Integral power-of-2 operations (bit_ceil/bit_floor/bit_width/has_single_bit) · **paper**：P0556R3P1956R1
- **规范/为什么引入**：cppreference `numeric/bit_ceil.html` etc + P0556R3/P1956R1: C++20 `<bit>` power-of-two helpers. Introduced to replace hand-written bit hacks.
- **用例**：`case.cpp`: static_asserts for has_single_bit/bit_width/bit_floor/bit_ceil (incl. 0, powers of two, uint64 bit 63) plus runtime table over 0,1,7,8,9,2^31.
- **实测**：three-way identical: cc=0, run_rc=0, md5 979970a7ecf4bc81f9f40bd99ec6816a.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
