# p2432r1-fix-ranges-istream-view — 支持

**paper**：P2432R1 · DR20: Fix ranges::istream_view
- **规范**：cppreference `ranges/basic_istream_view.html` DR 表 P2432R1：`ranges::istream_view` 改为 alias template；新增 `views::istream<T>` CPO。
- **为什么引入**：C++20 把 `ranges::istream_view` 做成函数模板、缺 CPO，与命名约定不符。
- **用例**：`case.cpp` `ranges::istream_view<int>` static_assert 为 `basic_istream_view<int,char>`，求和 s=6；`views::istream<int>(iss)` 求和 t=15。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 81ed88ea4c341268caaa68e5fa503236）。clang c++/11 头 rc=1。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
