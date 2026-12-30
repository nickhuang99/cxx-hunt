# p2281r1-adaptor-args-bind-by-value — 支持

**paper**：P2281R1 · DR20: Range adaptor objects bind arguments by value
- **规范**：cppreference `ranges.html` LWG 3509 (P2281R1)：range adaptor objects 按值保存尾随实参（decay-copy）。
- **为什么引入**：旧规则按引用绑定 pred 会随外部修改/临时对象悬垂；按值后语意稳定。
- **用例**：`case.cpp` `P p{2}; auto ad = views::filter(p); p.k=100;` 再遍历 `v|ad` 得 s=7（不受 p 修改影响）；`views::filter(P{3})` 得 t=4。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 ce54f6a361454ab37ddd9744f199c958）。clang c++/11 头 rc=0。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
