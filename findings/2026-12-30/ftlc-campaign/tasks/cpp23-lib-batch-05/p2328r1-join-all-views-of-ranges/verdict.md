# p2328r1-join-all-views-of-ranges — 支持

**paper**：P2328R1 · DR20: views::join should join all views of ranges
- **规范**：cppreference `ranges/join_view.html` Notes P2328R1：`views::join` 接受 inner range 为容器 prvalue 的 view。
- **为什么引入**：C++20 join_view 要求 `range_reference_t<V>` 本身是 view，`transform` 返回 prvalue string 时被拒。
- **用例**：`case.cpp` `v | views::transform(返回 string) | views::join` 输出 `ab!cd! n=6`；`views::join(vector<string>{"xy","z"})` m=3。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 7d1c9bfa0d0ddd2d4ed03103013ccc2b）。clang c++/11 头 rc=1。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
