# 15-vector-erase — erase / erase_if (std::vector)

**判定：支持**

- **规范**：P1115R3（C++20）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector/erase2.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[associative.reqmts] / [array.creation] / [array.ops] / [queue.ops] / [list.erasure] 等条款）。
- **为什么引入**：P1115R3 / P1209R0: non-member `std::erase(vec, v)` and `std::erase_if(vec, pred)` with a uniform return (count erased), replacing the erase-remove idiom.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界），反例 `n01neg.cpp`；完整矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers)；沙盒 /tmp/ftlc-b14-857vPT）：
  - case：three-way cc=0 run=0，stdout 逐字节相同（3 份 md5 均 `c46f434b6c7c1fefab899f9861898bbf`），out=`3 2 1 0 0 2 2|0 3|`
  - n01neg：n01neg : gcc_cc=1 clang_cc=1 ftlc_cc=1
- **判定依据**：正例三方 cc=0 run=0 同输出；反例三方一致 cc=1
- **FTM**：三方 `__cpp_lib_to_array=201907L`、`__cpp_lib_erase_if=202002L`、`__cpp_lib_three_way_comparison=201907L` 一致（`-dM -E` 实测，无 #701 类差异）。
- **环境**：ftlc 0.5.5 (x64-linux) source HEAD 04df8fc49ed8；g++ (GCC) 16.2.0；clang 23.1.7 (0b4c75388d8bbbc178)；Linux 5.15.0-185-generic
