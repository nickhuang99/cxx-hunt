# p2675r1-format-width-estimation — 支持

**paper**：P2675R1 · DR20: Improving std::format's width estimation
- **规范**：cppreference `utility/format/spec.html` “Estimated width”段；提案 P2675R1：宽度估计按 Unicode 显示宽度（East Asian Wide 占 2，combining/emoji 规则）。
- **为什么引入**：旧版把 CJK 字符按宽度 1 计，`{:>6}` 对「日本語」错位。
- **用例**：`case.cpp` `{:>5}` 对 `"ab"`/`"日本"`/emoji、`{:>4}` 对 `"á"`、`{:>6}` 对 `"日本語"`、`{:>100}` 得 len=100；三方输出一致（md5 79fc8297092ba456f3c30624945a2ac1）。
- **负例 `neg_bad_width.cpp`**：`format("{:5x}", "ab")` 三方 rc=1。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
