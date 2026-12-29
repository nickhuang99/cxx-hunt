# p2644r1-range-for-lifetime — Extending the lifetime of temporaries in range-based for loop initializer (FTM)*

**判定：支持**

- **规范**：P2644R1P2718R0CWG2659（Extending the lifetime of temporaries in range-based for loop initializer (FTM)*）；cppreference language/range-for.html §Temporary range initializer；ISO [stmt.ranged] 6.4；P2718R0
- **为什么引入**：C++23 前 range-for 对 range-initializer 中所有临时量只延长到 begin()/end() 表达式结束，`for (auto e : foo().items())` 悬空；P2644R1+CWG2659 把全部临时量（含返回引用成员涉及的）延长到循环结束。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：P2644R1+CWG2659（生命周期延长到整个循环）：for(int x : make()) 临时 R、for(int x : vector<int>{...}) 临时 vector（C++23 前 UB/悬空）、结构化绑定 [a,b] : vector<P>；三方 cc=0 输出 md5=bea1953d8f5f64d494a7f895469ccaa2（60 4 14）相同；FTM __cpp_range_based_for=202211L 三方相同

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
