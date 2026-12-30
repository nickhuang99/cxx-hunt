# p2418r2-non-const-formattable — DIFF

**paper**：P2418R2 · DR20: Add support for non-const-formattable types to std::format
- **规范**：cppreference `utility/format/formattable.html`（`/* formattable_with */` 用 `const Formatter cf; cf.format(t, fc)` 即 LWG 3636）与 `feature_test.html` P2418R2：放宽 formatter 要求，允许 generator 一类对象格式化。
- **为什么引入**：C++20 formatter 要求 `format(const T&, ctx)`，内部游标状态、只能非 const 格式化的类型无法使用。
- **正例 `case.cpp`**：`formatter<Gen>::format(Gen& g, ctx) const`，两次 `format("{}", g)` 输出 `[G(0)][G(1)]`，三方一致（md5 c6fca42fbc983f64c3cd0e4eb97efa14）。
- **负例 `neg_nonconst_format.cpp`（DIFF）**：`format(NV&, ctx)` 缺 `const` —— 需要 const Formatter 调用。gcc 16.2 / clang 23 编译 rc=1 拒绝；**ftlc rc=0 接受并运行输出 `[7]`**。
- **判定**：DIFF（gcc=clang 拒，ftlc 接受 ill-formed 程序）。最小复现 `neg_nonconst_format.cpp`；查重 `dedup-search.txt`（4 查询，最近 #334/#770 均非重复）；issue 草稿 `issue-draft.md`。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
