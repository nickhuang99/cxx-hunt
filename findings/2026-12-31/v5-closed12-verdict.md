# v5-closed12 verdict — FTLC 0.5.9 official x64-linux (wall-clock 16:1x CST, 2026-12-31)

- 包：https://www.staroceans.com/reports/ftlc-seed/ftlc-issue-suite-v5-closed12.tar.gz（16323B，实测 200，md5 `3c4555d52abaa417fb7e12672573ed08`，manifest 12 行、10 真源码、#1089/#686 has_code=false）
- 二进制：ftlc 0.5.9 x64-linux 官方（FTLC_NOCACHE=1，LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）
- 对照：g++ 16.2.0（-isystem libstdc++-16 头）/ C 文件用 -std=c17(ftlc) vs -std=c23(gcc)
- 口径：compile rc（`ftlc -O0 <std> case0.* -o bin`），rc=0 时再跑二进制记 run rc

| issue | 状态 | case | ftlc cc | ftlc run | gcc cc | gcc run | 备注 |
|---|---|---|---|---|---|---|---|
| 2182 | **open? → closed 08:11:18Z**（我提的，重复 #1959 已关） | case0.cpp | **1** | NA | 0 | 0 | `expected ')' but found '::'` 仍复现（这是原 bug 没修，issue 是因重复 #1959 关闭） |
| 1156 | open | case0.cpp | 0 | 4 | 0 | 4 | 两方输出一致（返回 4） |
| 1096 | open | case0.cpp | 0 | 0 | 0 | 0 | 两方一致 |
| 989 | open | case0.cpp | 1（链接阶段 no definition of main） | NA | 1 | NA | 单文件缺 main，-c 编译两方 rc=0（手工复核）；此例是 a64 相关不代表 x64 回归 |
| 1101 | open | case0.c | 1 | NA | 1 | NA | macOS 专属（pthread_get_stackaddr_np） |
| 1102 | open | case0.c | 1 | NA | 1 | NA | macOS 专属（mach/mach.h） |
| 1103 | open | case0.c | 1 | NA | 1 | NA | a64 专属（inline asm） |
| 253 | open | case0.cpp | 1 | NA | 1 | NA | 多文件例子（ns.h 等抽不出，缺头） |
| 485 | open | case0.cpp | 1 | NA | 1 | NA | 多文件/wasm import_module（host_signal 未定义） |
| 919 | open | case0.cpp | 1 | NA | 1 | NA | 多文件/dylib import（first 未定义） |

缺失 2 行（has_code=false）：#1089、#686（v5 包里无 case 文件）。

## 统计（12 行 manifest）
- 有源码可测 10 个：ftlc cc=0 2 个（1096、1156 两方 run 一致）；ftlc cc=1 8 个
- of these: ftlc-only 失败（ftlc=1 gcc=0）**1 个 = #2182**（且 #2182 是重复 #1959 被关）
- 双方同拒 7 个（1101、1102 是 macOS / 1103 a64 / 253、485、919 多文件抽取不完整 / 989 缺 main，-c 时两方 rc=0）
- 结论：0 个真回归；#2182 对应根因在 #1959 仍 open（同 bug 未修）
