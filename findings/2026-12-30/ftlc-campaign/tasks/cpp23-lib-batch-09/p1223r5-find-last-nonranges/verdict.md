# p1223r5-find-last-nonranges — find_last / find_last_if / find_last_if_not（非 ranges 的 std:: 名）

**判定：拒绝**

- **规范**：—；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/find last.html`。
- **为什么引入**：—（C++23 没有引入非 ranges 的 std::find_last；本题为存在性负例）
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=1 clang_cc=1 ftlc_cc=1；run_same=n/a；详见 result.txt 与 cmd.txt
- **依据/备注**：非 ranges std::find_last 三方都不存在：gcc 'find_last is not a member of std', clang 'no member named find_last', ftlc 'use of undeclared identifier find_last' → 三方一致拒绝（负例确认无误）。ranges 版见 p1223r5-ranges-find-last
- **FTM**：—

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
