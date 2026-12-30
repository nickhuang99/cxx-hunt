# p2231r1-constexpr-optional-variant — 支持

**paper**：P2231R1 · DR20: constexpr for std::optional and std::variant (FTM)* (FTM)*
- **规范**：cppreference `feature_test.html` `__cpp_lib_optional` 202106L (P2231R1)：`optional`/`variant` 的成员函数改为 constexpr。
- **为什么引入**：C++20 只 constexpr 化了 `operator*`/`value`，`emplace/swap/reset/operator=` 仍非 constexpr，破坏常量表达式使用。
- **用例**：`case.cpp` `constexpr int f()` 里 optional emplace/reset/operator=、variant emplace/swap/operator=，`static_assert(f()==58)`，运行输出 `f=58`。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 6f61280b48477e6815417838a700b89a）。clang c++/11 头 rc=1（partial）。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
