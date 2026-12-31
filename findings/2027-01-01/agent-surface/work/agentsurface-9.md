
## 9. 多文件 + gdb / 预处理 / --time / 硬化选项（06:05 CST，`work/extra2/`）
| 面 | 命令 | 实测 |
|---|---|---|
| 多文件 `-g -O0` + gdb | `ftlc -g -O0 -o multi main.cpp util.cpp`；`gdb -batch -ex 'break util.cpp:1' -ex run -ex bt ./multi` | 6448 B 静态 ELF with debug_info；gdb 断在 `util.cpp:1 add (a=40, b=2)`，`bt` = `#0 add at util.cpp:1 / #1 main () at main.cpp:3` |
| `-MD -MF` | `ftlc -MD -MF deps.d -c main.cpp -o main.o` | `deps.d`: `main.o: main.cpp` |
| `-E` / `-E -dM` | `ftlc -E main.cpp`；`ftlc -E -dM main.cpp \| grep __cplusplus` | 行标记 + 源码；`#define __cplusplus 202302L` |
| `-fsyntax-only` | `ftlc -fsyntax-only main.cpp` | rc=0 |
| `-S` | `ftlc -S -O2 main.cpp -o -` | 头 `# main.cpp: FTLC 0.5.10 -O3, the machine code of the program's functions (decoded by objdump; not meant to be re-assembled)` + `.text/.globl main` |
| `--time` | `ftlc --time -O2 -o multi_t main.cpp util.cpp` | lex+preprocess 2.47ms 24.3% / parse+sema 5.14ms 50.6% / lower to IR 0.35ms / optimize+codegen 1.91ms 18.8% / write object 0.29ms / total **10.16 ms**，另印 parallel loops 统计 |
| `-j 4` | `ftlc -j 4 -O2 -o multi_j main.cpp util.cpp` | rc=0，`sum=42` |
| `-ftrapv` | `ftlc -O0 -ftrapv -o ovf2 ovf2.cpp && ./ovf2` | `runtime error: signed integer overflow …`，**rc=1 停止**（UBSan 则继续跑） |
| `-fstack-protector-all` / `-fhardened` | 同源码 | rc=0，`sum=42` |
