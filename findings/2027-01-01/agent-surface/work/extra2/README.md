# 多文件构建 / gdb 调试 / 性能剖析面（help all 其它工具面）实测 05:2x CST

| 面 | 命令 | 实测输出 |
|---|---|---|
| 多文件 `-g -O0` + gdb | `ftlc -g -O0 -o multi main.cpp util.cpp`；`gdb -batch -ex 'break util.cpp:1' -ex run -ex bt ./multi` | 构建 rc=0，运行 `sum=42`；6448 B 静态 ELF with debug_info；gdb 断在 `util.cpp:1 add(a=40, b=2)`，`bt` 显示 `#0 add at util.cpp:1 / #1 main () at main.cpp:3` — 和 docs/targets/x64-linux.md 一致 |
| `-MD -MF deps.d` | `ftlc -MD -MF deps.d -c main.cpp -o main.o` | `deps.d`: `main.o: main.cpp`（一行） |
| `-E` | `ftlc -E main.cpp` | 末尾 `# 2 "main.cpp"` + 预处理后源码（行标记保留） |
| `-E -dM` | `grep __cplusplus` | `#define __cplusplus 202302L`（C++23）；C 侧默认 gnu23（未逐字节核实） |
| `-fsyntax-only` | `ftlc -fsyntax-only main.cpp` | rc=0（不写文件） |
| `-S` | `ftlc -S -O2 main.cpp -o -` | 头 `# main.cpp: FTLC 0.5.10 -O3, the machine code … (decoded by objdump…)` + `.text / .globl main`（是反汇编文本，不是可重汇编的 asm——文档已说明） |
| `--time` | `ftlc --time -O2 -o multi_t main.cpp util.cpp` | 分阶段：lex+preprocess 2.47ms 24.3% / parse+sema 5.14ms 50.6% / lower to IR 0.35ms / optimize+codegen 1.91ms 18.8% / write object 0.29ms / **total 10.16ms**；并打印 parallel loops 统计 |
| `-j 4` | `ftlc -j 4 -O2 -o multi_j main.cpp util.cpp` | rc=0，运行 `sum=42` |
| `-ftrapv` | `ftlc -O0 -ftrapv -o ovf2 ovf2.cpp && ./ovf2` | `ovf2.cpp:3:32: runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'`，**rc=1**（被 trap 停止，与 UBSan 继续跑不同） |
| `-fstack-protector(-all)` | `ftlc -O2 -fstack-protector-all -o multi_sp main.cpp util.cpp` | rc=0，运行 `sum=42` |
| `-fhardened` | `ftlc -O2 -fhardened -o multi_h main.cpp util.cpp` | rc=0，运行 `sum=42` |

结论：help all 的 Output/Diagnostics/Speed/Target 段所列 gcc 习惯用法（-MD/-E/-dM/-fsyntax-only/-S/--time/-j/-ftrapv/-fstack-protector/-fhardened/-g+多文件）均实跑可用；其中 `-S` 的输出是 objdump 风格反汇编（不可回汇编），`-ftrapv` 与 `-fsanitize=undefined` 的差别是「停」vs「继续」。
