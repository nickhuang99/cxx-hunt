# 14-ranges-range-size-aliases — ranges::range_size_t / range_difference_t / range_value_t

**判定：支持**

- **规范**：P0896R4（ranges CPO 系列，C++20）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/range_size_t.html (cpp/ranges/range_size_t)`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/` 条款 [range.sized] alias templates range_size_t/range_difference_t/range_value_t。
- **为什么引入**：range associated-type aliases: value_type, difference_type and unsigned size_type of a range.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例），反例 `n01neg.cpp` / 最小复现 `repro_min.cpp`（如有）；完整矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7）：
# 14-ranges-range-size-aliases — three-way -std=c++20 -O0 ; ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers)
# env: ftlc 0.5.5 (x64-linux)  / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc178 / Linux 5.15.0-185-generic
# cmd: see cmd.txt
-- case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   gcc run_rc=0 md5=e560b9be16850693cbc9920400259aa4 out=12 8 20|
   clang run_rc=0 md5=e560b9be16850693cbc9920400259aa4 out=12 8 20|
   ftlc run_rc=0 md5=e560b9be16850693cbc9920400259aa4 out=12 8 20|
-- n01neg : gcc_cc=0 clang_cc=0 ftlc_cc=0
   gcc run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 out=1|
   clang run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 out=1|
   ftlc run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 out=1|
- **判定依据**：case three-way cc=0 run=0 same md5 (vector/list/array/raw array aliases); n01neg non-range substitution check three-way cc=0 run=0 same
- **FTM**：ftlc `__cpp_lib_ranges=201911L` vs gcc/clang `202110L`（`__cpp_lib_string_view` 201606L vs 201803L）— 属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7
