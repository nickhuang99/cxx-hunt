# p2017r1-conditionally-borrowed-ranges — 支持

**paper**：P2017R1 · DR20: Conditionally borrowed ranges
- **规范**：提案 P2017R1；cppreference `ranges/borrowed_range.html`。`reverse_view/take_view/drop_view/drop_while_view/common_view/elements_view` 在 base 为 borrowed 时也 model `borrowed_range`。
- **为什么引入**：`s | views::reverse`（`s` 为 string_view 或 lvalue 容器）本不拥有数据，旧规则下 `borrowed_iterator_t<R>` 直接退化成 `dangling`，算法拿不到迭代器。
- **用例**：`case.cpp` string_view 上 reverse/take/drop/common 四个 `static_assert(borrowed_range)`；lvalue vector 的 reverse 也 borrowed；`views::all(rvalue vector)|reverse` 为 non-borrowed；`ranges::find_if` 取到 `'c'`。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 40fa9ba7d795b45342527d6805189dc7，`it=c own=0`）。clang c++/11 头 rc=1（缺 P2017R1）。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
