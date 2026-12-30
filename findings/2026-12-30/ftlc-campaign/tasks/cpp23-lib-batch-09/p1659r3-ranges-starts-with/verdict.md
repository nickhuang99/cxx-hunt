# p1659r3-ranges-starts-with — ranges::starts_with

**判定：支持**

- **规范**：P1659R3；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/starts with.html`。
- **为什么引入**：check whether a range starts with a given sequence.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：3-way cc=0 run md5 7d89b3ed99fad058f94b312d64862266; empty needle, longer needle, int vector, predicate, constexpr all same
- **FTM**：__cpp_lib_ranges_starts_ends_with=202106L gcc/clang, UNDEF ftlc (known #701 class)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
