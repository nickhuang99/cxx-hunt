# 01-p1357r1-unbounded-array-traits — Traits for (un)bounded arrays (FTM)*

**判定：支持**

- **规范**：P1357R1；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_bounded_array.html ; types/is_unbounded_array.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：区分有界数组与无界数组类型，供泛型代码做数组探测。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**正例 case.cpp：is_bounded_array_v<int[3]> / <int[3][4]> / <const int[3]>、is_unbounded_array_v<int[]> / <const volatile int[]> / <int[][4]>、非数组 int/int*/int(&)[]=false；常量求值 printf 三方一致 (md5 f11b1e15c631)。反例 n01neg.cpp `is_bounded_array_v<int(&)[3]>` 三方同拒 cc=1。**
- **FTM**：__cpp_lib_bounded_array_traits=201902L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 f11b1e15c63120e9a67efd4f5b2278f3 (1 1 1 1 0 0\n12 1\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
