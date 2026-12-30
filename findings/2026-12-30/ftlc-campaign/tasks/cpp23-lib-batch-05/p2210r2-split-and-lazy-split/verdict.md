# p2210r2-split-and-lazy-split — DIFF

**paper**：P2210R2 · DR20: views::lazy_split and redesigned views::split
- **规范**：cppreference `ranges/split_view.html`。C++20 的旧 split_view 拆成 `lazy_split_view`（const-base input-range）与新 `split_view`（要求 base 与 pattern 均 `forward_range`，结果 forward_range）。
- **为什么引入**：旧 split_view 缓存并复用第一段，对非 common_range / const base 支持差；新 split_view 要求 forward_range pattern 以保多遍语义。
- **正例 `case.cpp`**：`views::lazy_split(s, ',')` 与 `views::split(s, string_view(","))`，输出 `lazy=3 split=3 total=4`；三方 rc=0、md5 80cca420250f41b02c04426996a0603b 一致。
- **负例 `neg_split_char_pattern.cpp`（DIFF）**：`std::ranges::split_view<std::string_view, char>` —— `char` 不是 range（`forward_range<char>` 为 false），标准约束禁止该实例化。gcc 16.2 / clang 23 编译 rc=1（constraint failure），**ftlc rc=0 接受**。
- **判定**：DIFF（正例三方一致；负例接受 ill-formed 实例化）。最小复现 `neg_split_char_pattern.cpp`；查重 `dedup-search.txt`（3 查询 total 0）；issue 草稿 `issue-draft.md`。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
