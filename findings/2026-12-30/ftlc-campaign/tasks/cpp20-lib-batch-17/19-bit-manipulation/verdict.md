# 19-bit-manipulation — Bit manipulation (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：Bit manipulation · **paper**：P0553R4 / P0556R3 / P1956R1 (P0476R2 bit_cast) · **cxx std**：C++20 · **page**：cppreference `cpp/utility/bit`
- **为什么引入**：C++20 补齐位操作：bit_cast（P0476R2）、rotl/rotr/countl_zero/countr_*/popcount（P0553R4）、bit_ceil/bit_floor/bit_width/has_single_bit（P0556R3/P1956R1）。
- **用例** (`case.cpp`)：bit_cast（enum class<->uchar、位域 struct 往返、float->uint32 0x3f800000）、rotl/rotr(0x81,1)=3/192、rotl(0x12345678,8)、countl_zero/countl_one/countr_zero/countr_one/popcount、0 的边界、bit_ceil(17)=32/bit_floor=16/width=5/has_single_bit=10、bit_ceil(1)/bit_floor(0)/bit_width(0)；neg_signed_bitops.cpp（bit_width(-1)）三方 cc=1。
- **实测**：三方 cc=0 run=0 md5 1874f29a7969f015ae520eaf85efc566 一致（`cast=2|flags=5,17,200 bytes=4|f32=3f800000|rot=3,192,34567812|cnt=31,32,3,3,8|zero=32,32,0|ceil=32 floor=16 width=5 single=10|ceil1=1 floor0=0 width0=0|`）。
- **注**：__cpp_lib_bitops 201907L、__cpp_lib_bit_cast 201806L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
