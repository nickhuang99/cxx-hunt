# p2393r1-integer-class-types — DIFF

**paper**：P2393R1 · DR20: Cleaning up integer-class types
- **规范**：cppreference `iterator/is-integer-like.html` DR 表 LWG 3366/3376（P2393R1）：integer-class 类型与对应整型转换须可表示，integer-class 也可由非 class 类型（如 `__int128`）充当，把 `iota_view`/`iter_difference_t` 提宽到覆盖 >2^64 范围。
- **为什么引入**：C++20 的 `incrementable_traits`/`iter_difference_t` 遇到 `__int128` 算出 8 字节 `ptrdiff_t`，`iota_view<unsigned __int128>` 的 `size()` 对 2^100 长度溢出/归零。
- **用例 `case.cpp`**：`views::iota((unsigned __int128)0, (unsigned __int128)1 << 100)`。
  - gcc 16.2 / clang 23：`sz_eq=1|n_hi=1|diff_sz=32`
  - **ftlc**：`sz_eq=0|n_hi=0|diff_sz=8`（`range_difference_t` 退化为 8 字节，`size()` 错）
- **最小复现 `repro_min.cpp`**：`printf("%d", v.size() == ((unsigned __int128)1 << 100))` → gcc=1 clang=1 **ftlc=0**（`diff_sz` gcc/clang=32，ftlc=8）。
- **判定**：DIFF（gcc=clang 1/1，ftlc 0）。查重 `dedup-search.txt`（5 查询，最近 #1132/#998/#199 均非重复）；issue 草稿 `issue-draft.md`。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
