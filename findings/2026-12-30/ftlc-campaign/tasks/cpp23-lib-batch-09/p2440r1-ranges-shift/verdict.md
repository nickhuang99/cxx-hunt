# p2440r1-ranges-shift — ranges::shift_left / shift_right

**判定：支持**

- **规范**：P2440R1；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/shift.html`。
- **为什么引入**：shift elements toward an end of the range (ranges version of std::erase on front/back).
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：3-way cc=0 run md5 7c64ef8d48ceb8ce3cc3d6489947a9f1; n=0,2,5,9 and iterator form for both; subrange returned; n<0 is UB (gcc/clang abort rc=134, ftlc rc=0 — UB, not a DIFF)
- **FTM**：—

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
