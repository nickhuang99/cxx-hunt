# FTLC 作为「可嵌入的编译器」调研（HP，2027-01-02 11:4x CST，应 nick 邮件问、PM 转达）

两问：① ftlc 二进制多大、是不是 static、有没有库 API？② 5 分钟写个小 C++ 包装（fork/exec 或把二进制嵌进去）实测。

## ① 实测（全部本机数值）
| 项 | 值 |
|---|---|
| 官方 x64-linux（0.6.2，2027-01-01T17:25:13Z） | `ftlc-x64-linux` **33,318,528 B**（31.8 MiB，sha256 67616cd9…506d68） |
| 0.5.11 官方 | 30,559,360 B |
| 自建 stage1（/home/nick/work/ftlc-upstream/build/stage1） | 29,091,136 B |
| 其它 release assets | src.tar.gz 6.0MB；a64-linux 25.6MB；x64-windows 31.7MB；wasm64 26.1MB；cuda 43.8MB |
| file | `ELF 64-bit LSB executable, x86-64, SYSV, statically linked, no section header` |
| ldd | `not a dynamic executable` |
| 本机 PATH 上的 ftlc | **无**（`command -v ftlc` 空；HP 上用的是 /mnt/sda2/clangdev/ftlc-0.6.2/ftlc-x64-linux 下载的官方二进制） |

## ② 「有没有库 API」结论：**没有**（没有任何官方/文档化的「把 ftlc 当库链接进 C++ 程序」的接口）
依据（读的是 /home/nick/work/ftlc-upstream 的 docs 与 src）：
1. `docs/library.md` = 「Library additions」= ftlc 自带**标准库增补**（`<ftl/debug.h>`、`ftl::sha256`、`ftl::pcg32`）；不是编译器 API。
2. `docs/shared-libraries.md` = 用 ftlc 编译的**程序**可以 `dlopen` 别人的 .so（实验性，-fdlopen）；末段明文：「FTLC does not link shared libraries: `-lfoo` and `libfoo.so` … FTLC writes no shared libraries (`-shared`)」。
3. 源码是 **unity build**：`src/unity.cpp` 143 行 `#include` 全部 .cpp；`src/driver/main.cpp` 有 `int main(int argc, char** argv)`（:4469）。仓库里**没有** libftlc / C 头 / .a / 共享库目标，也没有导出 API。构建产物只有 `build/stage1/stage2`（整编译器可执行文件）和 `libimage.bin`（内嵌标准库镜像）。
4. 官方「扩展编译器」的路是 **插件**（docs/plugins.md）：`sh plugins/build.sh` 把自己的 plugin 编成新的 `ftlc-plugins` 二进制（`--plugins` 列表）——仍是「造一个自己的编译器二进制」，不是把编译器链接进你的程序。
5. 结论：想「集成」只有三条路 —— (a) 把整个二进制当资源嵌进你的程序再 exec（实测可行，见下）；(b) fork/exec 外部 ftlc；(c) 自己拿 src/unity.cpp 改 main 做嵌入式驱动（无文档、无 API，工作量大，属推断）。

## ③ 实测：两种小包装（都在 /tmp/ftlcwrap，5 分钟内跑通）
### A. fork/exec 包装器 `wrap_exec.cpp`（~20 行）
- `g++ -std=c++20 -O2 -static wrap_exec.cpp -o wrap_exec` → 1,100,056 B（glibc 静态）
- `FTLC_BIN=/mnt/sda2/clangdev/ftlc-0.6.2/ftlc-x64-linux ./wrap_exec hello.cpp`
  → `hello from ftlc-compiled program (wrapper demo)`，rc=0；产物 `/tmp/ftlcwrap/out.bin` = `statically linked, no section header`
- 同一个包装器用 ftlc 自己编译：`ftlc-x64-linux -std=c++20 -O2 wrap_exec.cpp -o wrap_exec_ftlc` → **29,504 B** 静态（比 g++ -static 小 37 倍），同样跑通 rc=0。

### B. 把 ftlc 二进制**嵌进**小程序 `selfembed.cpp` + `ftlc_blob.S`（`.incbin` 把 0.6.2 二进制放 .rodata，长度放 .data）
- `g++ -std=c++20 -O2 selfembed.cpp ftlc_blob.S -o selfembed` → 33,334,480 B（= 33,318,528 + ~16KB 包装器）
- 运行：把内嵌 blob 写到 `/tmp/ftlcwrap/embedded-ftlc`（大小相同、`cmp` 与原二进制**逐字节相同**）→ chmod +x → execv 编译 hello.cpp → 运行 → 同一句输出，rc=0。删掉解包文件后重跑也 rc=0（自动重新解包）。
- 坑（实测）：把 `ftlc_blob_len` 用 `.set` 放 .rodata 会报 `relocation R_X86_64_PC32 against absolute symbol ... disallowed`；改放 `.data` 的 `.quad` 即过。
- 这就是 nick 问的「把 FTLC 自己编进去」的可行形态：**不是链接成库，而是把二进制当资源嵌入**（Payload 33MB 是主要成本）。

## ④ 一句话给战报
FTLC 是 31.8 MiB 的静态 single binary（无 section header、无动态依赖），**不提供库 API**（无 libftlc/.a/C 头；只能当资源嵌入或 exec；要扩展编译器就用它的 plugin 机制重新编一个 ftlc-plugins）；「集成进小程序」实测可行：fork/exec 包装器 20 行、或用 .incbin 把 33MB 二进制嵌进可执行文件再落地 exec——两者都编译+运行出同一结果；用 ftlc 自己编包装器只有 29.5 KB。

（原始文件 /tmp/ftlcwrap/{wrap_exec.cpp,selfembed.cpp,ftlc_blob.S,hello.cpp}；本文件 commit 落 cxx-hunt。）
