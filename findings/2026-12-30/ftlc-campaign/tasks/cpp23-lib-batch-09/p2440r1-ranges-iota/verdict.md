# p2440r1-ranges-iota — ranges::iota

**判定：支持**

- **规范**：P2440R1；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/iota.html`。
- **为什么引入**：range-based iota returning {out, next-value}.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：3-way cc=0 run md5 d37cf69ea607aa973fa2f20232e4dbd0; full range/subrange/empty/constexpr
- **FTM**：__cpp_lib_ranges_iota=202202L (all 3 same)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
