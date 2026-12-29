# p2266r3-simpler-implicit-move — Simpler implicit move (FTM)*

**判定：支持**

- **规范**：P2266R3（Simpler implicit move (FTM)*）；cppreference language/return.html §Automatic move from local variables and parameters；ISO [class.copy.elision] 3
- **为什么引入**：C++11/17 的隐式 move 规则需「满足 move-eligible 且重载决议失败才回退」，P2266R3 简化为：return 的表达式是（可能加括号的）id 表达式且绑定到引用参数/自动变量时按右值处理，并把「隐式 move 参与重载决议」写清楚。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：返回值/返回右值引用的隐式 move（含 deleted copy 的按值参数 return s；S&& f(S&& r){return r;}）；三方 cc=0 输出 md5=2b93c17b3bdb9b17c0985664921ac4bb 相同（2|3|1 -1|4）；FTM __cpp_implicit_move=202207L 三方相同

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
