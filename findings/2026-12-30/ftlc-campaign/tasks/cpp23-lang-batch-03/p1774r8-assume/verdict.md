# p1774r8-assume — Attribute [[assume]]

**判定：支持**

- **规范**：P1774R8（Attribute [[assume]]）；cppreference language/attributes/assume.html（ISO 9.12.3 [dcl.attr.assume]）；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/
- **为什么引入**：P1774R8 把编译器内建 assume（__builtin_assume/__assume）标准化为 [[assume(expr)]]：向优化器表达假设，条件是假则行为未定义（CWG 2924 改为运行时 UB），且不引发对 expr 的求值。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：[[assume(x > 0)]] 语句形式；另测 [[assume(side(y)==3)]] 求值副作用：side() 不得被调用；三方 cc=0 输出 md5=0a7fb8fd5ca5aab01794a9253d58023a（42 3 0）相同；无专门 FTM（__cpp_attributes 三方同为 200809L）

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
