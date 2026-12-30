# p2508r1-basic-format-string — 支持

**paper**：P2508R1 · DR20: std::basic_format_string
- **规范**：cppreference `utility/format/basic_format_string.html` / `format.html` DR 表 P2508R1：`std::basic_format_string` 成为用户可见名字，暴露 `format_string`/`wformat_string`。
- **为什么引入**：C++20 只在实现内部有 `basic_format_string`；公开后便于写接受格式串的函数。
- **用例**：`case.cpp` `format_string<int> fs="{}"`、`format_args fa=make_format_args(x)`、`vformat("{0}-{0}", fa)`，输出 `[5] [5-5]`；`static_assert(is_same_v<format_string<int>, basic_format_string<char,int>>)`。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 f75fc07694ec5eb169ba994f4361f3f3）。clang c++/11 头 rc=1。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
