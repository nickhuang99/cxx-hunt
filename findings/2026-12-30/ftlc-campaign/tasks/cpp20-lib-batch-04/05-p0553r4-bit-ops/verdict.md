# 05-p0553r4-bit-ops — Bit operations: std::rotl(), rotr(), countl_zero(), countl_one(), countr_zero(), countr_one(), popcount() (FTM)*

**判定：支持**

- **规范**：P0553R4；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/bit_rotate.html ; numeric/popcount.html ; numeric/countl_zero.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：可移植且 constexpr 的位运算（旋转/计数/置位数/bit_width/bit_ceil）。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**static_assert 覆盖 rotl/rotr 8bit、countl_zero/countr_zero/countl_one/countr_one/popcount/has_single_bit/bit_width/bit_ceil/bit_floor；边界：shift>=width 归约、0 值的 popcount/countl_zero/bit_floor、0x80000000 的 bit_width=32；返回类型 static_assert；三方 md5 3b7abbe76d03。负向探针 n05neg（负数 shift 量）三方同样接受（unsigned 参数语义）。**
- **FTM**：__cpp_lib_bitops=201907L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 3b7abbe76d038745f90c8becc295c2af (2 8000000000000000\n123456789abcdef0 123456789abcdef0\n0 63 64 64\n0 32 32\n0 32\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
