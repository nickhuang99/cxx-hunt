# p2322r6-ranges-fold-left — ranges::fold_left

**判定：支持**

- **规范**：P2322R6；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/fold left.html`。
- **为什么引入**：range-based left fold.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：3-way cc=0 run md5 4aa46b9508d5c951e523f2623dfcb0ab; sum/lambda/non-commutative order/empty/iter/different init type/constexpr
- **FTM**：__cpp_lib_ranges_fold=202207L (all 3 same)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
