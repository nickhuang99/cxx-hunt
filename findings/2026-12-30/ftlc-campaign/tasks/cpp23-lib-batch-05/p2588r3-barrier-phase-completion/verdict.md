# p2588r3-barrier-phase-completion — 支持

**paper**：P2588R3 · DR20: std::barrier's phase completion guarantees (FTM)*
- **规范**：cppreference `thread/barrier.html` DR 表 P2588R3：放宽 phase completion 保证（completion 在本阶段到达后调用、线程在 completion 前不解除阻塞；允许硬件加速），明确 `arrive_and_drop`。
- **为什么引入**：C++20 对 phase completion 的强同步保证阻碍硬件加速；放宽后仍保证先跑 completion 再推进阶段。
- **用例**：`case.cpp` 2 线程 × 4 阶段 atomic completion 计数，校验 `arrive_and_wait` 返回时 `done >= i`（violations=0）；再测 `arrive_and_drop`。
- **实测**：三方编译 rc=0，run_rc=0，输出 `phases=4 violations=0` 一致（md5 eaab0e83a847f1979a57040b70e38939）。clang c++/11 头也 rc=0。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
