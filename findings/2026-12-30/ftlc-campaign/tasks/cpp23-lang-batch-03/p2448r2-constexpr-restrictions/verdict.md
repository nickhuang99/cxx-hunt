# p2448r2-constexpr-restrictions — Relaxing some constexpr restrictions (FTM)*

**判定：支持**

- **规范**：P2448R2（Relaxing some constexpr restrictions (FTM)*）；cppreference language/constexpr.html §constexpr function（`constexpr-suitable` 列表 C++23 起去掉「definitions of variables of static or thread storage duration」等条目）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（9.2.5 constexpr specifier）
- **为什么引入**：C++20 的 constexpr 函数体限制过严（不能含非 constexpr 调用/非字面量变量/goto），P2448R2 把「函数体合法」与「常量求值合法」解耦：只要不被常量求值，函数体可含任意语句。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：case.cpp 三方 cc=0 且输出 md5=8b256dfd3927aaed78808cb0bf78e5f4 相同（3 7 1|10 0 0|30）；FTM __cpp_constexpr ftlc=201304L vs gcc/clang=202211L（#701 类）；附 extra_unchecked_static_assert.cpp：constexpr 函数内 goto 的 static_assert，gcc/clang 拒、ftlc 只给 warning static assertion not checked 并 rc=0（候选 bug，见 issue-draft.md）

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
