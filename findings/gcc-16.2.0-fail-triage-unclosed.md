<!-- doc-class: findings -->
# GCC 16.2.0 gcc 套件逐 FAIL 归类（**尚未收口**，2026-12-09 22:36:39 冻结副本）

**状态：尚未收口。** 本表取自 unit `gopi-gcc16-check`（MainPID 2417852，`ExecMainStartTimestamp=2026-12-09 22:08:41 CST`）
仍在运行时冻结的四片 `.sum`/`.log` 副本 `frozen-223639/`（`/home/nick/.gopi/sessions/01a25b2b-f95d-7a04-838b-6f224d052115/frozen-223639/`，
`SHA256SUMS` 已落盘）。四片求和 `PASS=130992`、`FAIL=73`、official `# of` 行 **0**（`dg-extract-results.sh` 未合并）
⇒ **行号在本表里不可引用**（合并后全部失效），本表只做「测试名 + 选项 + 判定」级别的归类。
`g++`（`check-gcc-c++`）与 `libstdc++`（`check-target-libstdc++-v3`）的 `.sum` 仍 ABSENT，未起跑。

**归类判据（可重放）**：对每条 `.sum` 的 `FAIL:` 行，到对应分片的 `.log` 里找到同一条 `FAIL:` 行，
在它**之前 8 行窗口**内取第一条判定证据：
- 含 `<optimized out>` → `guality-optimized-out`（GDB 看不到被优化掉的变量，非编译器回归）
- 形如 `<实际值> != <期望值>` → `guality-value-mismatch`（guality.h 值不匹配，仍非诊断类）
- 8 行内无证据行 → `UNKNOWN`（需人工复核）

统计（`classify-summary.txt` 原文：`GUALITY_FAIL=73 optimized_out=68 other=5`）：
**68 optimized-out + 5 value-mismatch + 0 UNKNOWN + 0 真实语义回归**；73 条全部落在 `gcc.dg/guality/`（15 个测试名）。
交叉校验：`.log` 内 `^FAIL: gcc.dg/guality` 四片合计 73 == 四片 `.sum` 的 `^FAIL:` 合计 73。

**口径坑**：直接 `grep -c 'optimized out'` 四片合计 428，远大于 73 —— guality 用例打印断点回显与重试行，
同一 test+options 在 `.log` 里可重复出现（`pr36728-2.c -O2 -flto…` 出现 14 次）。只有上表口径与 `grep -c '^FAIL:'` 对得上。

生成脚本：`mktable.awk`（本表）、`cls3.awk`（统计），均在上述证据目录，可对 `frozen-223639/` 原样重放。

| # | 分片 | `.sum` 的 FAIL 行（测试名 + 选项 + 判定） | 归类 | `.log` 证据行（该 FAIL 行之前 8 行窗口内第一条判定证据） |
|---|---|---|---|---|
| 1 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg1 == 1` | guality-optimized-out | `<optimized out> != 1` |
| 2 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg2 == 2` | guality-optimized-out | `<optimized out> != 2` |
| 3 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg3 == 3` | guality-optimized-out | `<optimized out> != 3` |
| 4 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg4 == 4` | guality-optimized-out | `<optimized out> != 4` |
| 5 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg5 == 5` | guality-optimized-out | `<optimized out> != 5` |
| 6 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg6 == 6` | guality-optimized-out | `<optimized out> != 6` |
| 7 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg7 == 30` | guality-optimized-out | `<optimized out> != 30` |
| 8 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg1 == 1` | guality-optimized-out | `<optimized out> != 1` |
| 9 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg2 == 2` | guality-optimized-out | `<optimized out> != 2` |
| 10 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg3 == 3` | guality-optimized-out | `<optimized out> != 3` |
| 11 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg4 == 4` | guality-optimized-out | `<optimized out> != 4` |
| 12 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg5 == 5` | guality-optimized-out | `<optimized out> != 5` |
| 13 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg6 == 6` | guality-optimized-out | `<optimized out> != 6` |
| 14 | gcc | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg7 == 30` | guality-optimized-out | `<optimized out> != 30` |
| 15 | gcc | `FAIL: gcc.dg/guality/pr36728-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 14 y == 2` | guality-value-mismatch | `4194368 != 2` |
| 16 | gcc | `FAIL: gcc.dg/guality/pr36728-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 y == 2` | guality-value-mismatch | `4194368 != 2` |
| 17 | gcc | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 21 a.i == 4` | guality-optimized-out | `<optimized out> != 4` |
| 18 | gcc | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 21 a.j == 14` | guality-optimized-out | `<optimized out> != 14` |
| 19 | gcc | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 32 a[0] == 4` | guality-optimized-out | `<optimized out> != 4` |
| 20 | gcc | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 32 a[1] == 14` | guality-optimized-out | `<optimized out> != 14` |
| 21 | gcc | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 43 a.i == 4` | guality-optimized-out | `<optimized out> != 4` |
| 22 | gcc | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 43 a.j == 14` | guality-optimized-out | `<optimized out> != 14` |
| 23 | gcc | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 a.i == 4` | guality-optimized-out | `<optimized out> != 4` |
| 24 | gcc | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 a.j == 14` | guality-optimized-out | `<optimized out> != 14` |
| 25 | gcc | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 32 a[0] == 4` | guality-optimized-out | `<optimized out> != 4` |
| 26 | gcc | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 32 a[1] == 14` | guality-optimized-out | `<optimized out> != 14` |
| 27 | gcc | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 43 a.i == 4` | guality-optimized-out | `<optimized out> != 4` |
| 28 | gcc | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 43 a.j == 14` | guality-optimized-out | `<optimized out> != 14` |
| # | 分片 | `.sum` 的 FAIL 行（测试名 + 选项 + 判定） | 归类 | `.log` 证据行（该 FAIL 行之前 8 行窗口内第一条判定证据） |
|---|---|---|---|---|
| 1 | gcc1 | `FAIL: gcc.dg/guality/pr43051-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 34 c == &a[0]` | guality-optimized-out | `<optimized out> != (struct S *) 0x404060 <a>` |
| 2 | gcc1 | `FAIL: gcc.dg/guality/pr43051-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 39 c == &a[0]` | guality-optimized-out | `<optimized out> != (struct S *) 0x404060 <a>` |
| 3 | gcc1 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s1.f == 5.0` | guality-optimized-out | `<optimized out> != 5` |
| 4 | gcc1 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s1.g == 6.0` | guality-optimized-out | `<optimized out> != 6` |
| 5 | gcc1 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s2.f == 0.0` | guality-optimized-out | `<optimized out> != 0` |
| 6 | gcc1 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s1.f == 5.0` | guality-optimized-out | `<optimized out> != 5` |
| 7 | gcc1 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s1.g == 6.0` | guality-optimized-out | `<optimized out> != 6` |
| 8 | gcc1 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s2.f == 5.0` | guality-optimized-out | `<optimized out> != 5` |
| 9 | gcc1 | `FAIL: gcc.dg/guality/vla-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 sizeof (a) == 6` | guality-value-mismatch | `0 != 6` |
| # | 分片 | `.sum` 的 FAIL 行（测试名 + 选项 + 判定） | 归类 | `.log` 证据行（该 FAIL 行之前 8 行窗口内第一条判定证据） |
|---|---|---|---|---|
| 1 | gcc2 | `FAIL: gcc.dg/guality/loop-1.c   -O2  -DPREVENT_OPTIMIZATION  line 20 i == 1` | guality-optimized-out | `<optimized out> != 1` |
| 2 | gcc2 | `FAIL: gcc.dg/guality/loop-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 20 i == 1` | guality-value-mismatch | `0 != 1` |
| 3 | gcc2 | `FAIL: gcc.dg/guality/loop-1.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 20 i == 1` | guality-optimized-out | `<optimized out> != 1` |
| 4 | gcc2 | `FAIL: gcc.dg/guality/loop-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 i == 1` | guality-optimized-out | `<optimized out> != 1` |
| 5 | gcc2 | `FAIL: gcc.dg/guality/loop-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 i == 1` | guality-optimized-out | `<optimized out> != 1` |
| 6 | gcc2 | `FAIL: gcc.dg/guality/pr54519-6.c   -Os  -DPREVENT_OPTIMIZATION  line 11 x == 2` | guality-optimized-out | `<optimized out> != 2` |
| 7 | gcc2 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2  -DPREVENT_OPTIMIZATION  line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10` |
| 8 | gcc2 | `FAIL: gcc.dg/guality/pr54693-2.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10` |
| 9 | gcc2 | `FAIL: gcc.dg/guality/pr54693-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10` |
| 10 | gcc2 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10` |
| 11 | gcc2 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10` |
| 12 | gcc2 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 y == 20 - 2 * i` | guality-optimized-out | `<optimized out> != 20` |
| 13 | gcc2 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 z == 30 - 3 * i` | guality-optimized-out | `<optimized out> != 30` |
| 14 | gcc2 | `FAIL: gcc.dg/guality/pr56154-1.c  -Og -DPREVENT_OPTIMIZATION  line pr56154-1.c:20 x.a == 6` | guality-value-mismatch | `4 != 6` |
| # | 分片 | `.sum` 的 FAIL 行（测试名 + 选项 + 判定） | 归类 | `.log` 证据行（该 FAIL 行之前 8 行窗口内第一条判定证据） |
|---|---|---|---|---|
| 1 | gcc3 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25` |
| 2 | gcc3 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 6` |
| 3 | gcc3 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 117` |
| 4 | gcc3 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 8` |
| 5 | gcc3 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25` |
| 6 | gcc3 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 6` |
| 7 | gcc3 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 117` |
| 8 | gcc3 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 8` |
| 9 | gcc3 | `FAIL: gcc.dg/guality/pr54519-2.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25` |
| 10 | gcc3 | `FAIL: gcc.dg/guality/pr54519-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25` |
| 11 | gcc3 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25` |
| 12 | gcc3 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 6` |
| 13 | gcc3 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 117` |
| 14 | gcc3 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 8` |
| 15 | gcc3 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25` |
| 16 | gcc3 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 6` |
| 17 | gcc3 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 117` |
| 18 | gcc3 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 8` |
| 19 | gcc3 | `FAIL: gcc.dg/guality/pr54519-4.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25` |
| 20 | gcc3 | `FAIL: gcc.dg/guality/pr54519-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25` |
| 21 | gcc3 | `FAIL: gcc.dg/guality/pr54519-5.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25` |
| 22 | gcc3 | `FAIL: gcc.dg/guality/pr54519-5.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25` |
