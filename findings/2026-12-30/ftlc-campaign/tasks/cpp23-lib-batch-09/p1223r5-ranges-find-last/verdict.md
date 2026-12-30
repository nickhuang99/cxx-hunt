# p1223r5-ranges-find-last — ranges::find_last / find_last_if / find_last_if_not

**判定：支持**

- **规范**：P1223R5；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/find last.html`。
- **为什么引入**：find the LAST matching element (symmetric with find_first; returns subrange).
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：3-way cc=0 run md5 e63ab276c68247013060c2fd26ab4267; empty range -> empty subrange begin==end; iterator form + constexpr OK
- **FTM**：__cpp_lib_ranges_find_last=202207L (all 3 same)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
