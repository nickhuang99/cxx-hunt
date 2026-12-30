# 18-queue-spaceship — operator<=> (std::queue)

**判定：DIFF**

- **规范**：P1614R2（C++20）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue/operator_cmp.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[associative.reqmts] / [array.creation] / [array.ops] / [queue.ops] / [list.erasure] 等条款）。
- **为什么引入**：P1614R2 C++20 [queue.ops]: `template<three_way_comparable Container> compare_three_way_result_t<Container> operator<=>(queue, queue)`; only exists when the underlying container is three_way_comparable, returning `x.c <=> y.c`.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界），最小复现 `repro_min.cpp`；完整矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers)；沙盒 /tmp/ftlc-b14-857vPT）：
  - case：three-way cc=0 run=0，stdout 逐字节相同（3 份 md5 均 `ca2b5716c136493d670c362a7a2b3c2c`），out=`1 1 1|`
  - repro_min：gcc_cc=1 clang_cc=1 ftlc_cc=0（ftlc 接受，gcc/clang 拒绝）
- **判定依据**：正例三方编译运行一致；反例 gcc/clang 拒绝而 ftlc 接受 → DIFF（见 repro_min.cpp / dedup-search.txt / issue-draft.md）
- **FTM**：三方 `__cpp_lib_to_array=201907L`、`__cpp_lib_erase_if=202002L`、`__cpp_lib_three_way_comparison=201907L` 一致（`-dM -E` 实测，无 #701 类差异）。
- **环境**：ftlc 0.5.5 (x64-linux) source HEAD 04df8fc49ed8；g++ (GCC) 16.2.0；clang 23.1.7 (0b4c75388d8bbbc178)；Linux 5.15.0-185-generic
