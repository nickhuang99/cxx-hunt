# p2325r3-view-not-default-initializable — 支持

**paper**：P2325R3 · DR20: view does not require default_initializable (FTM)*
- **规范**：cppreference `ranges.html` / `container/span.html` 与 `feature_test.html` P2325R3：`view` 不再要求 `default_initializable`。
- **为什么引入**：C++20 `view` 要求 semiregular，导致 `span<T,3>`、非默构 move-only view 过不了适配器约束。
- **用例**：`case.cpp` `MoveOnlyView`（`default ctor = delete`，仅 move）+ `static_assert(!default_initializable)` + `views::take(std::move(v),1)`=1；`iota|filter`=4。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 ec8f2ace48bd562991452dece989e68e，`s=1 k=4`）。clang c++/11 头也 rc=0。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
