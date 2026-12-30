# p2162r2-visit-derived-variant — 支持

**paper**：P2162R2 · DR17: std::visit() for classes derived from std::variant (FTM)*
- **规范**：cppreference `utility/variant/visit2.html` DR 表 P2162R2 (LWG 3052)：`std::visit` 也接受 public 继承自 `std::variant` 的类型（原为 unspecified/被拒）。
- **为什么引入**：派生类曾被 formatter/visit 的模板参数推导排除；放宽后派生类可与 `visit` 组合。
- **用例**：`case.cpp` `struct D : std::variant<int,std::string>` + `using variant::variant`，`std::visit` 单/双变参，输出 `s=102 r=int`。
- **实测**：三方编译 rc=0，run_rc=0，输出一致（md5 c03780c76dd9d1734daf59ce94d8fff8）。clang c++/11 头同 rc=0（libstdc++ 11.3 起已实现）。
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic。
- **三方口径**：`-std=c++23 -O0`。ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`；gcc16: `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++`；clang23: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` + `-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++`（SANDBOX.md §4 的 `/usr/include/c++/11` 头无 `<format>`；本批 `<format>`/ranges 页追加 c++/16.2.0 头三通道，见 result.txt `clang_c++11hdr=` 列）。
- **实测**：见同目录 `result.txt`（三方 compile rc / run rc / stdout md5）。
