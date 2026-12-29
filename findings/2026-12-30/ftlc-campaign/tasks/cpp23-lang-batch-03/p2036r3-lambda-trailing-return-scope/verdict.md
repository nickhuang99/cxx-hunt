# p2036r3-lambda-trailing-return-scope — DR11: Change scope of lambda trailing-return-type

**判定：DIFF**

- **规范**：P2036R3P2579R0（DR11: Change scope of lambda trailing-return-type）；cppreference language/lambda.html（lambda scope / trailing-return-type）；ISO [basic.scope.lambda]（本地草案 /mnt/sda3/diabloforum/cxx-2026-12-02/basic.scope.lambda.html）：'A lambda-expression E introduces a lambda scope that starts immediately after the lambda-introducer'；P2036R3 / P2579R0
- **为什么引入**：C++11/17/20 里 lambda 的 trailing-return-type 名字查找看不到本 lambda 的 init-capture（那是 C++14 特性，引入时漏改作用域规则），导致 `[n=1]() -> decltype(n)` 找不到 n；P2036R3（DR，回溯 C++11）把 lambda 作用域起点改到 lambda-introducer 之后，使 trailing-return-type 能看到 init-capture/参数；P2579R0 补 capture-initializer 作用域。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=1；详见 result.txt 与 cmd.txt
- **依据/备注**：gcc/clang（P2036R3 是 DR，回溯到 C++11）接受 [n=4](int y)->decltype(n){return n+y;}，输出 md5=3c44fecdd0dc7b6cca2f9977815d4e6b（6|6|3.5|5）；ftlc cc=1：error: use of undeclared identifier 'n'（decltype 里的 init-capture 名找不到）；最小复现 min_repro.cpp 一条语句；反例 neg_undeclared.cpp 三方都拒；已查重（GitHub search 0 命中）→ issue-draft.md

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
