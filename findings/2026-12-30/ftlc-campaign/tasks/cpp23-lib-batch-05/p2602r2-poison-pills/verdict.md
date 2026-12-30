# p2602r2-poison-pills — 支持

**paper**：P2602R2 · DR20: Poison Pills are Too Toxic (FTM)*
- **规范**：cppreference `ranges/begin.html`、`ranges/end.html`、`ranges/size.html`、`ranges/rend.html` DR 表 P2602R2：移除/简化 `ranges::begin/end/size` 的 deleted poison pill，ADL 找到的友元 `begin/end/size` 不再被遮蔽。
- **为什么引入**：deleted poison pill 在 ADL 中与用户 `begin(T&)` 二义（LWG 3480 directory_iterator 等），太毒。
- **用例**：`case.cpp` 同型于 gcc `testsuite/std/ranges/access/p2602.cc`：`A` 友元 `begin(A const&)`、`B` 友元 `begin(B&)`，四个 asserts `range<A>`, `range<A const>`, `range<B>`, `!range<B const>`；friend `size(Test const&)` 经 `ranges::size` 得 7；输出 `s=3 sz=7`。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 e89935dd9b418b4c52e7433459699913）。clang c++/11 头 rc=1（未做 P2602R2）。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
