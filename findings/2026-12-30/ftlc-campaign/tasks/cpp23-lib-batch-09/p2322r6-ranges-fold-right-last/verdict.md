# p2322r6-ranges-fold-right-last — ranges::fold_right_last

**判定：支持**

- **规范**：P2322R6；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/fold right last.html`。
- **为什么引入**：right fold using the last element as init, returns optional.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：3-way cc=0 run md5 5c5f9a2ac85f75d100252cacfe9fed19; empty->nullopt, single->element
- **FTM**：—

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
