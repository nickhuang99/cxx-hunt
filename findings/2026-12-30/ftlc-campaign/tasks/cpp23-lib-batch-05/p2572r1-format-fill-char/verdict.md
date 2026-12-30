# p2572r1-format-fill-char — 支持

**paper**：P2572R1 · DR20: std::format fill character allowances
- **规范**：cppreference `utility/format/spec.html` fill-and-align；提案 P2572R1 (LWG 3576/3639)：fill 字符允许任意 Unicode 标量值（含多字节 UTF-8），只禁 `{` `}`。
- **为什么引入**：旧条文「any character other than { or }」未明确 char 编码下 character 边界，按字节处理会让 U+3042、emoji 等填错位。
- **用例**：`case.cpp` `"{:あ<5}"`、`"{:😀>5}"`、`"{:─^7}"`、`"{:>5}"`；三方输出 `[42あああ]|[😀😀😀😀7]|[───1───]|[   ab] len=5` 一致（md5 25826023f87fe128eb6152f90277c3b9）。
- **负例 `neg_brace_fill.cpp`**：`"{:{<5}"` 三方 rc=1（未转义 `{` 不能当 fill）。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
