# p2216r3-format-compile-time-checks — 支持

**paper**：P2216R3 · DR20: Compile-time format string checks; Reducing binary code size of std::format() family (FTM)*
- **规范**：cppreference `utility/format/format.html` DR 表 P2216R3：`std::format` 第一参改为 `std::basic_format_string`，其构造为 `consteval`，非法格式串编译期报错。
- **为什么引入**：C++20 仅在运行时抛 `format_error`；consteval 解析让错串编译期被拒并缩小二进制。
- **正例 `case.cpp`**：`format("{} {}",1,2)`、`std::format_string<int> fs="v={}"`、`vformat("{1}/{0}", make_format_args(x,y))`，输出 `[1 2] [v=7] [9/7]` 三方一致（md5 b9a2ca8d352486f127c75e1630fa01b3）。
- **负例 `neg_bad_format_string.cpp`**：`format("{:d}", "str")` 三方编译 rc=1（gcc/clang consteval 失败；ftlc `format: invalid format spec`）。
- **判定**：支持（正例三方一致，负例同拒）。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
