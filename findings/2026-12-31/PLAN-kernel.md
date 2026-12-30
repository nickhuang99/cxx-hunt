# PLAN-kernel.md — Linux kernel 源码编译战线（FTLC 0.5.9 x64，切片方案）

## 1. 取料
- Linux kernel 官方 tar：`https://cdn.kernel.org/pub/linux/kernel/v6.x/linux-6.12.13.tar.xz`（下完记 sha256）。
- 现状：上游 #1208（robang74，0.5.5 编 kernel 报 `scripts/Kconfig.include:50 this assembler is not supported` 与 `unknown assembler invoked`）、#1814（lzcc）、以及 bedair81 的 <linux/*> 头缺口 #1720 #1591 #1727 #1719。

## 2. 切片（不做 make kernel，不做 Kconfig）
- 选 20–50 个自包含 C 文件（kernel/、lib/、mm/ 中不依赖 asm/Kconfig 复杂链）：如 `lib/string.c`、`lib/math/*.c`、`lib/ctype.c`、`lib/list_sort.c`、`lib/rbtree.c`、`lib/radix-tree.c`、`lib/kfifo.c`、`lib/sort.c`、`mm/util.c`、`kernel/sys.c`、`kernel/notifier.c`、`kernel/printk/printk.c`（逐个探）。
- 命令：`ftlc -std=gnu11?` — 先用 `ftlc -std=gnu17 -O0 -D__KERNEL__ -DCONFIG_64BIT -include ...` 不强制 -include 先用 `-Ilinux/include -Ilinux/arch/x86/include -Ilinux/include/uapi ...`；对照 `gcc 16.2.0` 同 flags（gcc 能直接读内核头）。
- 头依赖：内核头需要生成文件（`include/generated/autoconf.h` 等）——如缺，用最小 `-DCONFIG_*` 补，不改 gcc 侧（两侧同 flags）。

## 3. 第一失败点分类（报数口径）
- build-system（Kconfig/Makefile/asm 汇编器调用）— 引用 #1208/#1814，不重复提
- GCC 扩展（asm goto、__attribute__、内建、-fno-* 等）
- 缺 <linux/*> 头 / 头文件解析差异（ftlc 自己的 include 集）
- 真 bug（ftlc 诊断错 / accepts-invalid / wrong code）
- 每个真 bug → ≤40 行最小复现 → godbolt 短链 → issue（Dedup + comment）。

## 4. 日配额
- 首轮：下载 + 切片 20–50 文件全跑 + 分类 + 首批数字；之后每天扩切片；每 2 小时回执。

## 5. 报告
- `findings/2026-12-31/ftlc-linux-kernel.md`。
