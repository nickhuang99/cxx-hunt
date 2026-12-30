# p2770r0-stashing-iterators-flattening — 支持

**paper**：P2770R0 · DR20: Stashing Stashing Iterators For Proper Flattening
- **规范**：cppreference `regex/regex_iterator.html` DR 表 P2770R0 (LWG 3698)：`regex_iterator`/`regex_token_iterator` 是 stashing iterator，改成 `input_iterator`（不再是 `forward_iterator`）。
- **为什么引入**：stashing iterator 的 `operator*` 返回内部成员对象的引用，同一存储被反复覆写，不满足 forward_iterator 的多遍语义；误标为 forward 破坏算法假定。
- **用例**：`case.cpp` 两个 `static_assert(std::input_iterator<...>)` + `static_assert(!std::forward_iterator<...>)`（`regex_iterator` 与 `regex_token_iterator`），遍历计数。
- **实测**：三方 `-std=c++23 -O0` 编译 rc=0，run_rc=0，输出一致（md5 4c84423b9f3b9c24345d5d3ae329c666，`n=3 total=9 m=3`）。clang c++/11 头下 `!forward_iterator` 断言失败（libstdc++11 未实现 P2770R0）；c++/16.2.0 头 rc=0。
- **判定**：支持（正例三方一致）。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
