# p2415r2-view-with-ownership — 支持

**paper**：P2415R2 · DR20: view with ownership (FTM)*
- **规范**：cppreference `ranges/all_view.html` DR 表 P2415R2：`views::all` 对非 view 的 rvalue range 返回 `owning_view`。
- **为什么引入**：C++20 `views::all(rvalue vector)` 返回 subrange，悬垂且 borrowed 判定错。
- **用例**：`case.cpp` `views::all(std::move(v))` 与 `views::all(vector{1,2,3})` 都 `static_assert` 为 `owning_view<vector<int>>` 且 non-borrowed；lvalue `views::all(v)` 仍是 ref_view；输出 `s=12 t=6`。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 a943bfc5913b3ad48fd5e0b1bebdee08）。clang c++/11 头 rc=1。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
