# 10-p0426r1-constexpr-string — constexpr std::string (FTM)*

**判定：DIFF**

- **规范**：P0426R1+P1032R1+P0980R1；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：std::string 可在常量求值中使用（constexpr char_traits + string 操作）。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**正例 case.cpp：constexpr 下 += / push_back / append / insert / erase / resize / 下标赋值 / compare / find / rfind / substr / char_traits；三方 cc=0 同输出 md5 71f74fd625f4。**反例 repro_min.cpp/n10neg.cpp**：`constexpr int f(){ std::string s="ab"; return (int)s[5]; } static_assert(f()==0);` gcc/clang 拒 cc=1（非 integral constant expression），ftlc 收 cc=0 且断言通过（ftlc 常量求值未诊断 string 越界 UB）；同一性质 p10b/p10c/p10e（越界 s[10]、返回越界元素）均 ftlc cc=0。见 issue-draft.md。**
- **FTM**：__cpp_lib_constexpr_string：ftlc 未定义，gcc/clang=201907L → 属 known #701（宏缺失），不另报
- **依据/备注**：正例 case.cpp 三方 cc=0 同输出（md5 71f74fd625f4）；反例 n10neg/repro_min.cpp：常量求值中 std::string 越界 s[5]（长度2）gcc/clang 拒（非 integral constant expression），ftlc 收且 static_assert 通过；ftlc 也未定义 __cpp_lib_constexpr_string（known #701 类，不另报）→ DIFF（常量求值 UB 未诊断），issue-draft.md
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
