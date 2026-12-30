# p2372r3-chrono-formatter-locale — 支持

**paper**：P2372R3 · DR20: Fixing locale handling in chrono formatters (FTM)*
- **规范**：cppreference `utility/format/format.html` feature_test 202110L（P2372R3+P2418R2）：chrono formatter 默认 locale-independent（"C" locale），`L` 选项才进入本地化（LWG 3547）。
- **为什么引入**：C++20 chrono 格式化默认读全局 locale，与 `std::format` 其它类型「默认不本地化，`L` 才本地化」矛盾。
- **用例**：`case.cpp` `duration<double>(4.25)` 的 `{:%S}`/`{:L%S}`、`seconds(125)` 的 `{:%M:%S}`/`{:L%M:%S}`、`hh_mm_ss`；三方输出一致（md5 64b9c5cd20d2d0460e9becf77f65c28f）。
- **附注**：默认 locale 为 C，未能区分 `L` 差异；探针 `format(loc, "{:L}", 1.5)` ftlc 输出 `1.5` 而 gcc/clang `1,5` —— 属已报 #734（std::format ignores the locale-specific L option），不重复报。
- **判定**：支持（正例三方一致；locale 差异为 known #734）。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
