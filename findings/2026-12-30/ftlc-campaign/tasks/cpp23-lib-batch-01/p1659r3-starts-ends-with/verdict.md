# p1659r3-starts-ends-with — ranges::starts_with() and ranges::ends_with() (FTM)*

**判定：支持**

- **规范**：P1659R3（ranges::starts_with() and ranges::ends_with() (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：给通配 ranges 算法增加 ranges::starts_with / ends_with（C++20 已有 string 版），使范围也能前缀/后缀判断。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：ranges::starts_with/ends_with on string_view + views::iota ranges, md5 0b1b5270 same all 3 (short-circuit + empty needle)
- **FTM**：(no macro defined in ftlc; gcc/clang libstdc++ too?)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
