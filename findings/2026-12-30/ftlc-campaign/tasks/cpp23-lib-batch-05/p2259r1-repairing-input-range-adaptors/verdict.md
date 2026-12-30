# p2259r1-repairing-input-range-adaptors — 支持

**paper**：P2259R1 · DR20: Repairing input range adaptors and std::counted_iterator
- **规范**：cppreference `iterator/counted_iterator.html` DR 表 P2259R1：修复 input range 适配器 concept 过严问题；`counted_iterator` 的 member typedef 修复 `iterator_traits`。
- **为什么引入**：C++20 `views::take`/`counted_iterator` 的 concept 检查过严会把合法纯 input range 判成不满足，LWG 回溯到 C++20。
- **用例**：`case.cpp` 自写 pure input iterator + range；`views::take(r,3)` 求和 6；`views::counted(InputIt{a},2)` 计数 2；`static_assert(input_range<Range>)`。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 d523784d90432c40e5e77d7d00d381bf，`s=6 k=2`）。clang c++/11 头也 rc=0。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
