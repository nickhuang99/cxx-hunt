# p2647r1-constexpr-static-var — Permitting static constexpr variables in constexpr functions (FTM)*

**判定：支持**

- **规范**：P2647R1（Permitting static constexpr variables in constexpr functions (FTM)*）；cppreference language/constexpr.html §constexpr function；P2647R1；ISO [dcl.constexpr]
- **为什么引入**：C++11 起 constexpr 函数体内不得有 static 变量，即便它是 constexpr；P2647R1 允许在 constexpr 函数内定义 static constexpr 变量（只读常量，不需要变体求值）。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：constexpr int f(int x){ static constexpr int base=100; return base+x; } + static_assert；constexpr 函数内的 static constexpr 数组；三方 cc=0 输出 md5=8091028f1456002a15ee46a3ae6a8f6a（105 2）相同；无专门 FTM 探针（三方都不定义 __cpp_constexpr_static_var）

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
