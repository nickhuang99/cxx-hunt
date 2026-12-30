# 19-p0586r2-safe-integral-comparisons — Safe integral comparisons (FTM)*

**判定：DIFF**

- **规范**：P0586R2；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/intcmp.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：std::cmp_equal/less/greater...：有符号/无符号安全比较，避免通常算术转换陷阱；只接受标准/扩展整数类型。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**正例 case.cpp：cmp_equal(-1,1u)=0 / cmp_less=1 / cmp_greater=0（规避通常算术转换陷阱）、int max vs unsigned max、long long max vs unsigned long long max、(-1LL,0ULL)、short vs unsigned；pair 转换构造；三方 md5 d7ab6db3465a。**反例 repro_min.cpp/n19bool.cpp**：`std::cmp_equal(true, 1)` 中 bool 不是标准整数类型（[utility.intcmp]/1），gcc/clang 由 libstdc++ static_assert 拒 cc=1，ftlc 接受 cc=0（run rc=1）→ DIFF；与已报 #1121（cmp_equal 接受 double）同根因（无实参类型检查），issue-draft.md 建议并入 #1121。**
- **FTM**：__cpp_lib_integer_comparison_functions=202002L (all 3)
- **依据/备注**：正例 case.cpp 三方 cc=0 同输出（md5 d7ab6db3465a）；反例 n19bool/repro_min.cpp：`std::cmp_equal(true, 1)` bool 非标准整数类型（[utility.intcmp]/1 仅标准/扩展整数），gcc/clang 因 libstdc++ static_assert 拒 cc=1，ftlc 接受 cc=0 run=1 → DIFF；与已报 #1121（cmp_equal 接受 double，C++23）同根因（缺实参类型检查），issue-draft.md 建议作为 #1121 补充而非新 issue
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
