# p1989r2-string-view-range — Range constructor for std::basic_string_view

**判定：支持**

- **规范**：P1989R2（Range constructor for std::basic_string_view）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：给 std::basic_string_view 增加范围构造函数（从 contiguous_range 如 string 直接构造），消除 string→string_view 的显式转换样板。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：string_view from iterators / string range md5 3b40e3d4 same all 3
- **FTM**：__cpp_lib_string_view

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
