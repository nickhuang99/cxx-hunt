# docs/shared-libraries.md（dlopen, experimental）与 docs/targets.md 实测（HP 本机 0.5.10 x64）

## dlopen（dl.cpp）
| 命令 | 输出 |
|---|---|
| ftlc -O2 -o dl_nodl dl.cpp；./dl_nodl | `dlopen failed: FTLC loads shared libraries only in a program built with -fdlopen`，rc=1；file: statically linked ELF |
| ftlc -fdlopen -O2 -o dl_dl dl.cpp；./dl_dl | `dlopen libm.so.6 ok at 0x176f02d0` / `cos(0.0) = 1.000`，rc=0；file: dynamically linked，ldd 见 libc.so.6 + libdl.so.2 |
| ./dl_dl libnothere.so | `dlopen failed: libnothere.so: cannot open shared object file: No such file or directory`，rc=1 |
| ftlc -fdlopen -pie -o dl_pie dl.cpp | 警告 `-pie has no effect with -fdlopen: the program loads at a fixed address`（与文档一致） |

结论：与 docs/shared-libraries.md 逐条一致（-fdlopen 前 dlopen 返回 null 并说明原因；带 -fdlopen 打开 libm 并调用 dlsym 的 cos；-pie 无效并按文档警告）。

## targets / -march（arch.cpp）
| 命令 | 输出 |
|---|---|
| ftlc -march=x86-64 -o arch_x86 arch.cpp && ./arch_x86 | `ok` rc=0；file: ELF executable x86-64 |
| ftlc -pie -o arch_pie arch.cpp && ./arch_pie | `ok`；file: `ELF 64-bit LSB pie executable, x86-64, static-pie linked` |
| ftlc -march=native -o arch_nat arch.cpp && ./arch_nat | `ok` rc=0 |
| ftlc -march=x86-64 -O3 -S arch.cpp -o - | 头两行 `# arch.cpp: FTLC 0.5.10 -O3, the machine code of the program's functions (decoded by objdump; not meant to be re-assembled)` + `.text`（-S 可用） |

多 target：文档写明「Each target is its own compiler binary; there is no -target option」；本机只装了官方 x64-linux 二进制（以及 ftl-ts），a64-linux/a64-macos/x64-windows/wasm 是各自的独立二进制，未下载未测（如实记录，不外推）。docs/targets.md 列出的状态（x64-linux stable，其余 experimental）与二进制分发一致。
