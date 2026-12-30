# p2302r4-ranges-contains — ranges::contains / contains_subrange

**判定：支持**

- **规范**：P2302R4；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/contains.html`。
- **为什么引入**：membership / substring test for ranges without find!=end.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：3-way cc=0 run md5 6a93d379f60b36d4fc375278a154033a; empty needle=1, longer needle=0, projection, constexpr all same
- **FTM**：__cpp_lib_ranges_contains=202207L (all 3 same)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
