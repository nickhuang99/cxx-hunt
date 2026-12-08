<!-- doc-class: normative -->
# GCC 14.4.0 DejaGnu 三套件：逐 FAIL 归类与证据

**数据源**：`systemd --user` 串行链 `gopi-gcc14-check`
（MainPID `3935118`，cwd `/mnt/sda1/gccdev/gccs-build/14.4.0`，
脚本 `/home/nick/.gopi/sessions/01a251c5-702c-79f0-a3c7-abf211422f25/wrk/gcc14-check.sh`）
**归类工具**：`tools/sum-fail-triage.sh`（本仓，本 run 新增）
**基线**：本文件的全部数字都可复算——`.sum` 用 `grep '^#'` / `grep -c '^PASS'`，
`.log` 用行号引用。凡「推算」都显式标注。

---

## 零、结论（先看这一节）

| 套件 | `.sum` 状态 | FAIL | 类别 | **真实语义回归** |
|---|---|---|---|---|
| `check-gcc-c` | **已收口**（`2026-12-08 23:19:30`，5 行 `# of`，含 `# of unexpected failures 91`） | **91** | 80 `guality-optimized-out` / 11 `guality-value-mismatch` / 0 诊断类 / 0 超时 | **0**（**收口态实测分类**，见 §3.3） |
| `check-gcc-c++` | **刚启动、未收口**（`23:27:29`：`g++.sum` 165 599 B，PASS **1825**，`# of` = **0**） | 无数据 | — | 无数据 |
| `check-target-libstdc++-v3` | **尚未开始**（`libstdc++.{sum,log}` 不存在） | 无数据 | — | 无数据 |

**结论句**：`check-gcc-c` **已收口**，**91 个 FAIL / 真实语义回归 = 0**，且每条的
`CATEGORY` + `SUM-LINE` + `LOG-LINE` + 证据原文现在**都可引用**（§3.3，108 行逐条表）；
`g++` 与 `libstdc++` 本 run 拿不到可用数据（第 1 套件收口后链才进入第 2 套件，收尾时刻只跑了 1825 / 243589 ≈ 0.75%，§四给了实测）。

收口后 §3.3 给出的是**可引用的行号**，不是「候选集」：

1. **类别**：80 / 11 / 17（`-`/FAIL/XPASS），`80 + 11 = 91 = grep -c '^FAIL'`，
   `91 + 17 = 108` = 工具输出行数。官方 `# of unexpected failures` = 正文复算 = **91**。
2. **行号**：`SUM-LINE` 108/108 回读 `.sum` 与 TESTNAME 逐字相等；`LOG-LINE`
   11/11 的 `value-mismatch` 回读 `.log` 与证据原文逐字相等，80/80 的 `optimized-out`
   回读行都含 `<optimized out>`，17/17 的 XPASS 回读行都逐字等于判定行（§3.3 的三条自一致核对）。
3. **`82 / 9` 的来历已查明**：那是**工具修正前**的数字，不是另一份数据 ——
   把修正前版本从 git 历史取出、在本 run 的收口 `.sum` 上重跑，精确复现 82/9；
   修正后重跑得 80/11，差异**恰 2 条**且逐条指到 `gcc.log` 行号（§3.3.4）。

**方法先立后验**：`tools/sum-fail-triage.sh` 先用 GCC 15.3.0 三份**已收口**的历史 `.sum`
自测（§二），再用同一判据处理 14.4.0（§三）。

**但必须点名**：历史数据自测**没有**验出工具的真 bug —— 它只是"两次都由同一份代码算出同样的结果"。
真 bug 是被一份**答案已知的合成样本**验出来的（4 条里错 2 条，§3.3.7 修正记录）。
历史数据自测只能证明"没崩 / 跨套件一致"，不能证明"判对"。这条教训比本文件任何一个数字都更该被后来者读。

---

## 一、方法：为什么必须「回 .log 取行号」，不能「看名字猜」

DejaGnu 的 `.sum` 只写判定，不写原因。同一个 `FAIL:` 背后至少六种完全不同的东西：

| 类别 | 判据（**都要 .log 证据行**） | 是不是编译器回归 |
|---|---|---|
| `xpass-expected-success` | `.sum` 判定是 `XPASS:` | 不是（意外成功） |
| `guality-optimized-out` | 判定行窗口内有 `$1 = <optimized out>` | 不是（GDB 看不到被优化掉的变量） |
| `guality-value-mismatch` | 判定行**前一行**是 `<实际> != <期望>`（如 `0 != 1`） | 通常不是（调试信息质量） |
| `timeout-killed` | 窗口内有 `WARNING: program timed out` | 不是（机器慢/用例本身慢） |
| `excess-errors-diag` | 窗口内有 `error:` / `internal compiler error` / `segmentation fault` | **可能是** |
| `pytest-harness-fail` | `short test summary info` + `FAILED ...::test_xxx` | 需人判（外部 pytest 编排） |
| `no-evidence` | 以上皆无，或该用例在 `.log` 里根本没有判定行 | **必须显式暴露**，不许塞进别类 |

两个真实坑，都是本 run 用数据踩出来的：

1. **分片行号在合并后全部失效。** 并行 `runtest` 产生 `gcc/` `gcc1/` `gcc2/` `gcc3/`
   四份分片 `.sum`，合并时 `gcc/Makefile:4445-4462` 先把每份改名 `*.sum.sep`，再用
   `contrib/dg-extract-results.sh` **重写成单份** `gcc.sum`——**`.log` 同样被重写**
   （`dg-extract-results.sh -L`）。所以分片阶段的行号在收口文件里指向别的内容，
   引用它就是伪造证据。工具因此对「没有 `# of unexpected failures` 汇总行」的 `.sum`
   直接 `exit 3` 拒绝；需要**只取类别**时显式传 `ALLOW_PARTIAL=1`，输出会打 `WARNING`
   并声明行号不可引用（上一 run 就是这么拿到分片态类别的）。
2. **`libstdc++` 的 `exit status is 1` + `Excess errors 为空` 极容易被误判成语义回归。**
   实测 15.3.0：8 条这样的判定（4 个用例 × FAIL+UNRESOLVED），`.log` 里对应的全是
   `WARNING: program timed out`（行 23349 / 53578 / 83299 / 96803），一条真诊断都没有。
   不串行单跑取证就下结论 = 假的语义回归。

---

## 二、工具自测：GCC 15.3.0 三份已收口 `.sum`（实测）

原始输出落在 `/home/nick/.gopi/sessions/01a255da-646b-76e0-a9ad-72d3af6de31e/selftest-15.3.0-triage.txt`
（本 run 证据目录，不进 git）。

### 2.1 `gcc-15.3.0`：86 FAIL + 17 XPASS（官方汇总行与正文复算一致）

```
official  # of expected passes     209377      recount ^PASS       209377
official  # of unexpected failures 86          recount ^FAIL       86
official  # of unexpected successes 17         recount ^XPASS      17
official  # of expected failures   1545        recount ^XFAIL      1545
```

| 类别 | 条数 | 例（`.sum` 行号 → `.log` 行号） |
|---|---|---|
| `guality-optimized-out` | **78** | 118276 → 355483 `<optimized out> != 1` |
| `xpass-expected-success` | **17** | 118168 `XPASS: gcc.dg/guality/example.c -O0 execution test` |
| `guality-value-mismatch` | **7** | 118288 → 355516 前一行 `0 != 1` |
| `pytest-harness-fail` | **1** | 130274 → 418198 `FAILED ...bad-pragma.py::test_messages_have_embedded_urls`；418199 是 `.sum` 对应的 `FAIL:` 行 |
| `no-evidence` | **0** | — |

**真实语义回归 = 0**（`excess-errors-diag` 0 + `no-evidence` 0）。

**证据窗稳健性（实测）**：`WIN=15`（默认）与 `WIN=40` 两次运行**结果完全一致**
（78 / 17 / 7 / 1）。这一点是本 run 修完工具 3 个 bug **之后**测的（见 §3.3.7 的修正记录）；
修之前 `WIN=15` 与 `WIN=40` 会给出不同的 79/17/6 与 78/17/7 —— 差异正是工具 bug 的症状。
现在窗口放大不影响结论，说明归类不再依赖「marker 恰好落在几行内」。

### 2.2 `g++-15.3.0`：1 FAIL

| 类别 | `.sum` → `.log` |
|---|---|
| `guality-optimized-out` | 199199 → 572329 `<optimized out> != 40`（`g++.dg/guality/pr55665.C`） |

### 2.3 `libstdc++-15.3.0`：4 FAIL + 4 UNRESOLVED

| 类别 | 条数 | 证据 |
|---|---|---|
| `timeout-killed` | **8** | `.log` 23349 / 53578 / 83299 / 96803 均为 `WARNING: program timed out` |

`# of unexpected failures 4`、`# of unresolved testcases 4`，正文复算一致。
**这 8 条的真实成因是超时，不是 regex 语义回归**——但要最终定性，按约束必须**串行单独重跑**
这 4 个用例（见 §五 后续任务）。

---

## 三、`check-gcc-c`（14.4.0）：分片过程 → 收口 → 逐 FAIL 表

**采集时刻**：逐分片表 `2026-12-08T22:30:58+08:00`，合计行为 `2026-12-08T22:31:15+08:00`，
收口为 `2026-12-08T23:19:30+08:00`（本 run；unit `active (running)`，`NRestarts=0`）。
**§3.2 / §3.2.1 / §3.4 是过程记录（分片口径，行号不可引用），§3.3 是收口后的可引用结果。**

### 3.1 收口判据与被推翻的中间态（诚实的时序）

**收口不是「`grep -c '^# of'` > 0」一条就能判的**——本 run 在这一条上差点写错，必须留下来：

| 时刻 | `gcc/gcc.sum` | 判据表现 | 真收口？ |
|---|---|---|---|
| `22:57:20` | 四份并行分片，`grep -c '^# of'` = **0** | 明显未收口 | ✗ |
| `23:18:11` | `# of` = **4**，PASS **53692** / FAIL **35** | **`tools/sum-fail-triage.sh` 未打 `ALLOW_PARTIAL` 也 `exit 0` 并出表** | **✗ 假收口** |
| `23:19:30` | `# of` = **5**，PASS **197990** / FAIL **91** / 202 538 行 | 四份分片 `gcc.sum` 已改名为 `*.sum.sep`（`gcc1..3` 的 `.sum` 消失），`chain.log` 出现 `suite=gcc … summary_line=1` | ✓ |

**23:18 那一行是本文件最该记住的坑**：`gcc/gcc.sum` 是**合并目标文件**，它自己在分片跑完
自己的份额时就会先写出一份「看起来完整」的 `# of` 块（PASS 53692 / FAIL 35），而此刻
`gcc1..3` 三份分片仍在跑——80 秒后同一文件变成 197990 / 91，**数字差近 4 倍**。
工具只查「有没有汇总行」，查不出「汇总行是不是全量」，所以它当时也放行了。
**可引用的收口判据**必须是下面三条同时成立：

1. 合并目标 `.sum` 的 `mtime` 已停止变化（连续两次 `stat` 一致）；
2. `gcc1/ gcc2/ gcc3/` 三份分片 `.sum` 已消失（或出现过 `*.sum.sep`）；
3. `wrk/chain.log` 里 driver 自己写了收尾行 `suite=gcc rc=0 … summary_line=1`。

本 run 最终采信的收口时刻 `23:19:30` 三条全部成立（证据表在 §3.3 开头）。

### 3.2 分片实测（逐份 `22:30:58`；合计 `22:31:15`）

| 分片 | PASS | FAIL | XPASS | UNRESOLVED | XFAIL |
|---|---|---|---|---|---|
| `gcc/gcc.sum` | 41111 | 35 | 0 | 0 | 343 |
| `gcc1/gcc.sum` | 37774 | 6 | 11 | 0 | 318 |
| `gcc2/gcc.sum` | 39633 | 47 | 5 | 0 | 230 |
| `gcc3/gcc.sum` | 38624 | 3 | 1 | 0 | 343 |
| **合计** | **157142** | **91** | **17** | **0** | **1234** |

表格「合计」行是四份**同一时刻**（`22:30:58`）逐份相加 **157142**。
17 秒后（`22:31:15`）再取一次全量 `grep -h '^PASS' | wc -l` 已是 **157656**——
两次采样的差 514 是这 17 秒的真实增量（≈1814 PASS/min，与此前速率一致），不是统计口径差异。
**引用合计必须同时引用时刻**，否则同一份分片集合会给出不同总数。

**进度（实测，三种口径并列；分子分母都写明，可复算）**：

| 口径 | 分子 | 分母 | 进度 |
|---|---|---|---|
| PASS 总量 | `grep -h '^PASS' gcc*/gcc.sum \| wc -l` = **157656** | 15.3.0 已收口 `gcc.sum` 的 `# of expected passes` = **209377** | **75.3%** |
| `.exp` 个数 | 57 | 15.3.0 的 181 | 31.5% |
| **按 .exp 加权的 PASS**（最实） | 已完成 57 个 `.exp` 在 15.3.0 里贡献 **176811** PASS | 209377 | **84.4%** |

第三种口径是本 run 新算的，分子算法可复算：把 14.4.0 已出现的 `.exp` 名单取出，去 15.3.0
的 `gcc.sum` 里按 `^Running` 分段统计这些 `.exp` 的 PASS 数（实测 **176811**）。
它与 75.3% 的差说明**已完成的 `.exp` 里还留着未跑完的尾部判定**（同一 `.exp` 的分片批次
还在别的进程里跑）。

`.exp` 计数口径严重低估的原因是**巨型项密集在尾部**。按 15.3.0 同套件统计，仍未开始的
`.exp` 里最大的几项：

```
27590  gcc.target/i386/i386.exp
 2659  gcc.misc-tests/outputs.exp
  292  gcc.misc-tests/gcov.exp
  252  gcc.misc-tests/godump.exp
  240  gcc.target/x86_64/abi/abi-x86_64.exp
  240  gcc.target/i386/math-torture/math-torture.exp
```

即**剩余的 15.6% 里有一半以上是 `gcc.target/i386/i386.exp` 一个字面就要跑 27590 个 PASS**。

**`22:41:39` 复核：`i386.exp` 已经开始，但只跑了 160 / 27590**（
`grep -h '^PASS' gcc*/gcc.sum | grep -c 'gcc.target/i386/'` = 160；
15.3.0 同文件在 `i386.exp` 段内贡献 27590）。也就是说，**当下剩余的全部约 4.1 万 PASS 里，
压倒性多数是这一个 `.exp`**。这一条是 §3.4 不能线性外推的直接依据：它决定了 ETA 只能给区间。

### 3.2.1 最新采样（`2026-12-08T22:57:20+08:00`，写完本节时的实况）

| 指标 | 实测值 |
|---|---|
| `grep -h -c '^PASS' gcc*/gcc.sum \| paste -sd+ \| bc` | **178663** |
| 进度（÷ 209377） | **85.3%** |
| `i386.exp` 已跑（`grep -c 'gcc.target/i386/'`） | **8167 / 27590** |
| `grep -c '^# of' gcc/gcc.sum`（0 = 未收口） | **0** |
| FAIL / XPASS | **91 / 17**（自 `22:30:58` 起**未变**） |

**FAIL 数从 22:30 到 22:57 一直是 91**，而 PASS 涨了约 2.1 万 —— 这段新增的用例一条都没失败，
与「全部集中在 `guality`，且 `guality.exp` 早已跑完」的画像一致。

### 3.3 收口后的实测逐 FAIL 表（行号可引用）

**收口时刻（实测，两个证据同时到位）**：

| 证据 | 实测值 |
|---|---|
| `gcc.sum` mtime / 大小 | `2026-12-08 23:19:30` / 16 122 641 B / 202 538 行 |
| `gcc.log` mtime / 大小 | `2026-12-08 23:19:35` / 94 163 006 B / 635 523 行 |
| `grep -c '^# of'` | **5**（含 `# of unexpected failures`） |
| driver 自己的收尾行（`wrk/chain.log`） | `suite=gcc rc=0 secs=6029 … sum_bytes=16122641 summary_line=1` |
| 合并的痕迹（实测） | 四份分片的 `gcc.sum` 已改名为 `*.sum.sep`（`find -name '*.sum.sep'` → **4** 个：`gcc/ gcc1/ gcc2/ gcc3/`），`gcc1..3` 下的 `gcc.sum` 与原 `gcc-parallel/` 协调目录均已消失 |

**汇总行（官方）与正文复算，逐项相等**：

```
official  # of expected passes     197990     recount ^PASS       197990
official  # of unexpected failures 91         recount ^FAIL       91
official  # of unexpected successes 17        recount ^XPASS      17
official  # of expected failures   1524       recount ^XFAIL      1524
official  # of unsupported tests   2721       recount ^UNSUPPORTED 2721
official  # of unresolved testcases <ABSENT>  recount ^UNRESOLVED  0
```

**命令**（不传 `ALLOW_PARTIAL`，工具 `exit 0`；原始输出保全在
`<session>/triage-closed.out`，逐条表另存 `<session>/rows.tsv`）：

```bash
B=/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite
tools/sum-fail-triage.sh $B/gcc/gcc.sum $B/gcc/gcc.log gcc-14.4.0-check-gcc-c
```

**三条独立的自我一致性核对（全部通过，命令见 §3.3.6）**：

| 核对 | 做法 | 结果 |
|---|---|---|
| `SUM-LINE` 自一致 | 表里每行第 2 列当行号回读 `gcc.sum`，与同行的 TESTNAME 逐字比较 | **108/108 相等**（0 处不符） |
| `LOG-LINE` 指向正确 | 11 条 `value-mismatch`：`sed -n "<LOG-LINE>p" gcc.log` 必须**逐字等于** EVIDENCE | **11/11 相等** |
| `LOG-LINE` 指向正确（其余） | 80 条 `optimized-out`：该行必须含 `<optimized out>`；17 条 XPASS：该行必须逐字等于判定行 | **80/80 与 17/17 全通过** |

**证据窗稳健性**：`WIN=15`（默认）与 `WIN=40` 两次运行类别合计完全一致
（80 / 17 / 11），与 §二.1 对 15.3.0 的稳健性结论同形。

**类别合计（收口态实测）**

| 类别 | 条数 | 判据（`.log` 证据） |
|---|---|---|
| `guality-optimized-out` | **80** | 判定行 ±15 行内最近的 `<optimized out>` |
| `guality-value-mismatch` | **11** | 判定行**紧邻上一行**是 `<实际> != <期望>` |
| `xpass-expected-success` | **17** | `.sum` 判定为 `XPASS:` |
| `excess-errors-diag` | **0** | — |
| `timeout-killed` | **0** | — |
| `no-evidence` | **0** | — |

`80 + 11 = 91 = grep -c '^FAIL'`；`91 + 17 = 108` = 工具输出行数。**真实语义回归 = 0。**

> **旁证口径**：合并后的 `gcc.log` 里 `<optimized out>` 出现 **395** 次、`WARNING: program timed out`
> **0** 次、`internal compiler error` **4** 次——那 4 次全部属于
> `gcc.dg/plugin/crash-test-ice-stderr.c` / `crash-test-write-though-null-stderr.c`
> 两个**故意制造 ICE 的插件自测**（`.log` 398195 / 398202 / 398209 / 398220），
> 其判定是 **XFAIL**（预期失败），不在 91 条 FAIL 内。不计入 `excess-errors-diag`。

#### 3.3.1 `guality-optimized-out`（80 条，按 `SUM-LINE` 升序）

| CATEGORY | SUM-LINE | LOG-LINE | TESTNAME | 证据原文 |
|---|---|---|---|---|
| `guality-optimized-out` | 111872 | 335448 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg1 == 1` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111873 | 335457 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg2 == 2` | `<optimized out> != 3` |
| `guality-optimized-out` | 111874 | 335472 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg3 == 3` | `<optimized out> != 4` |
| `guality-optimized-out` | 111875 | 335487 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg4 == 4` | `<optimized out> != 5` |
| `guality-optimized-out` | 111876 | 335503 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg5 == 5` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111877 | 335513 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg6 == 6` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111878 | 335522 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg7 == 30` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111881 | 335542 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg1 == 1` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111882 | 335551 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg2 == 2` | `<optimized out> != 3` |
| `guality-optimized-out` | 111883 | 335567 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg3 == 3` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111884 | 335576 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg4 == 4` | `<optimized out> != 5` |
| `guality-optimized-out` | 111885 | 335591 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg5 == 5` | `<optimized out> != 6` |
| `guality-optimized-out` | 111886 | 335606 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg6 == 6` | `<optimized out> != 30` |
| `guality-optimized-out` | 111887 | 335621 | `gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg7 == 30` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111891 | 334671 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 16 arg1 == 1` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111892 | 334681 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 16 arg2 == 2` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111893 | 334691 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 16 arg3 == 3` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111894 | 334701 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 16 arg4 == 4` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111895 | 334711 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 16 arg5 == 5` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111896 | 334721 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 16 arg6 == 6` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111897 | 334730 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 16 arg7 == 30` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111900 | 334750 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 18 arg1 == 1` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111901 | 334760 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 18 arg2 == 2` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111902 | 334770 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 18 arg3 == 3` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111903 | 334780 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 18 arg4 == 4` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111904 | 334790 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 18 arg5 == 5` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 111905 | 334799 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 18 arg6 == 6` | `<optimized out> != 30` |
| `guality-optimized-out` | 111906 | 334805 | `gcc.dg/guality/pr36728-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 18 arg7 == 30` | `Breakpoint 1, foo (arg7=<optimized out>, arg6=<optimized out>, arg5=<optimized out>, arg4=<optimized out>, arg3=<optimized out>, arg2=<optimized out>,` |
| `guality-optimized-out` | 112570 | 369785 | `gcc.dg/guality/pr43051-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 34 c == &a[0]` | `Breakpoint 1, bar (c=<optimized out>, c@entry=0x404060 <a>, v=1, e=e@entry=0x404070 <a+16>) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/g` |
| `guality-optimized-out` | 112573 | 369813 | `gcc.dg/guality/pr43051-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 39 c == &a[0]` | `Breakpoint 1, bar (c=<optimized out>, c@entry=0x404060 <a>, v=1, e=e@entry=0x404070 <a+16>) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/g` |
| `guality-optimized-out` | 113131 | 359881 | `gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 y == 25` | `Breakpoint 1, fn2 (x=x@entry=98, z=<optimized out>, y=<optimized out>) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-1.c:23` |
| `guality-optimized-out` | 113132 | 359881 | `gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 z == 6` | `Breakpoint 1, fn2 (x=x@entry=98, z=<optimized out>, y=<optimized out>) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-1.c:23` |
| `guality-optimized-out` | 113134 | 359914 | `gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 y == 117` | `<optimized out> != 8` |
| `guality-optimized-out` | 113135 | 359927 | `gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 z == 8` | `Breakpoint 1, fn2 (y=<optimized out>, z=<optimized out>, x=36) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-1.c:20` |
| `guality-optimized-out` | 113139 | 359961 | `gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 y == 25` | `Breakpoint 1, fn2 (y=<optimized out>, z=<optimized out>, x=98) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-1.c:23` |
| `guality-optimized-out` | 113140 | 359970 | `gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 z == 6` | `Breakpoint 1, fn2 (y=<optimized out>, z=<optimized out>, x=98) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-1.c:23` |
| `guality-optimized-out` | 113142 | 359989 | `gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 y == 117` | `<optimized out> != 8` |
| `guality-optimized-out` | 113143 | 359989 | `gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 z == 8` | `<optimized out> != 8` |
| `guality-optimized-out` | 113186 | 360249 | `gcc.dg/guality/pr54519-2.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | `<optimized out> != 25` |
| `guality-optimized-out` | 113191 | 360289 | `gcc.dg/guality/pr54519-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | `<optimized out> != 25` |
| `guality-optimized-out` | 113235 | 360820 | `gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 y == 25` | `Breakpoint 1, fn2 (y=<optimized out>, z=<optimized out>, x=98) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-3.c:23` |
| `guality-optimized-out` | 113236 | 360820 | `gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 z == 6` | `Breakpoint 1, fn2 (y=<optimized out>, z=<optimized out>, x=98) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-3.c:23` |
| `guality-optimized-out` | 113238 | 360858 | `gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 y == 117` | `<optimized out> != 8` |
| `guality-optimized-out` | 113239 | 360871 | `gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 z == 8` | `Breakpoint 1, fn2 (y=<optimized out>, z=<optimized out>, x=36) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-3.c:20` |
| `guality-optimized-out` | 113243 | 360904 | `gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 y == 25` | `<optimized out> != 6` |
| `guality-optimized-out` | 113244 | 360910 | `gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 z == 6` | `Breakpoint 1, fn2 (y=<optimized out>, z=<optimized out>, x=98) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-3.c:23` |
| `guality-optimized-out` | 113246 | 360938 | `gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 y == 117` | `<optimized out> != 8` |
| `guality-optimized-out` | 113247 | 360938 | `gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 z == 8` | `<optimized out> != 8` |
| `guality-optimized-out` | 113290 | 361215 | `gcc.dg/guality/pr54519-4.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | `<optimized out> != 25` |
| `guality-optimized-out` | 113295 | 361260 | `gcc.dg/guality/pr54519-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | `<optimized out> != 25` |
| `guality-optimized-out` | 113330 | 361554 | `gcc.dg/guality/pr54519-5.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | `<optimized out> != 25` |
| `guality-optimized-out` | 113335 | 361599 | `gcc.dg/guality/pr54519-5.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | `<optimized out> != 25` |
| `guality-optimized-out` | 113378 | 361746 | `gcc.dg/guality/pr54519-6.c   -Os  -DPREVENT_OPTIMIZATION  line 11 x == 2` | `Breakpoint 1, f1 (x=<optimized out>, y=0) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/gcc.dg/guality/pr54519-6.c:11` |
| `guality-optimized-out` | 113443 | 362538 | `gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 x == 10 - i` | `Breakpoint 1, foo (x=<optimized out>, x@entry=10, y=<optimized out>, y@entry=20, z=<optimized out>, z@entry=30) at /mnt/sda1/gccdev/gccs/gcc-14.4.0/gc` |
| `guality-optimized-out` | 113444 | 362542 | `gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 y == 20 - 2 * i` | `<optimized out> != 30` |
| `guality-optimized-out` | 113445 | 362542 | `gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 z == 30 - 3 * i` | `<optimized out> != 30` |
| `guality-optimized-out` | 114241 | 350040 | `gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s1.f == 5.0` | `<optimized out> != 6` |
| `guality-optimized-out` | 114242 | 350050 | `gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s1.g == 6.0` | `<optimized out> != 0` |
| `guality-optimized-out` | 114243 | 350060 | `gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s2.f == 0.0` | `<optimized out> != 6` |
| `guality-optimized-out` | 114245 | 350085 | `gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s1.f == 5.0` | `<optimized out> != 6` |
| `guality-optimized-out` | 114246 | 350100 | `gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s1.g == 6.0` | `<optimized out> != 5` |
| `guality-optimized-out` | 114247 | 350110 | `gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s2.f == 5.0` | `<optimized out> != 6` |
| `guality-optimized-out` | 115487 | 365815 | `gcc.dg/guality/sra-1.c   -O2  -DPREVENT_OPTIMIZATION  line 43 a.j == 14` | `<optimized out> != 14` |
| `guality-optimized-out` | 115495 | 366136 | `gcc.dg/guality/sra-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 43 a.j == 14` | `$1 = <optimized out>` |
| `guality-optimized-out` | 115498 | 366153 | `gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 a.i == 4` | `<optimized out> != 14` |
| `guality-optimized-out` | 115499 | 366163 | `gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 a.j == 14` | `<optimized out> != 4` |
| `guality-optimized-out` | 115500 | 366173 | `gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 32 a[0] == 4` | `<optimized out> != 14` |
| `guality-optimized-out` | 115501 | 366188 | `gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 32 a[1] == 14` | `<optimized out> != 4` |
| `guality-optimized-out` | 115502 | 366198 | `gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 43 a.i == 4` | `<optimized out> != 14` |
| `guality-optimized-out` | 115503 | 366198 | `gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 43 a.j == 14` | `<optimized out> != 14` |
| `guality-optimized-out` | 115511 | 365891 | `gcc.dg/guality/sra-1.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 43 a.j == 14` | `<optimized out> != 14` |
| `guality-optimized-out` | 115519 | 365983 | `gcc.dg/guality/sra-1.c   -Os  -DPREVENT_OPTIMIZATION  line 43 a.j == 14` | `$1 = <optimized out>` |
| `guality-optimized-out` | 115522 | 366000 | `gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 21 a.i == 4` | `<optimized out> != 14` |
| `guality-optimized-out` | 115523 | 366015 | `gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 21 a.j == 14` | `<optimized out> != 4` |
| `guality-optimized-out` | 115524 | 366025 | `gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 32 a[0] == 4` | `<optimized out> != 14` |
| `guality-optimized-out` | 115525 | 366035 | `gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 32 a[1] == 14` | `<optimized out> != 4` |
| `guality-optimized-out` | 115526 | 366050 | `gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 43 a.i == 4` | `<optimized out> != 14` |
| `guality-optimized-out` | 115527 | 366050 | `gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 43 a.j == 14` | `<optimized out> != 14` |
| `guality-optimized-out` | 115556 | 366566 | `gcc.dg/guality/vla-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 24 i == 5` | `<optimized out> != 34` |
| `guality-optimized-out` | 115557 | 366566 | `gcc.dg/guality/vla-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 24 sizeof (a) == 17 * sizeof (short)` | `<optimized out> != 34` |

#### 3.3.2 `guality-value-mismatch`（11 条，按 `SUM-LINE` 升序）

| CATEGORY | SUM-LINE | LOG-LINE | TESTNAME | 证据原文 |
|---|---|---|---|---|
| `guality-value-mismatch` | 111391 | 356643 | `gcc.dg/guality/loop-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 20 i == 1` | `0 != 1` |
| `guality-value-mismatch` | 112183 | 338716 | `gcc.dg/guality/pr36728-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 14 y == 2` | `4194368 != 2` |
| `guality-value-mismatch` | 112192 | 338823 | `gcc.dg/guality/pr36728-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 y == 2` | `4194368 != 2` |
| `guality-value-mismatch` | 112202 | 337902 | `gcc.dg/guality/pr36728-4.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 14 y == 2` | `-14231 != 2` |
| `guality-value-mismatch` | 112211 | 338019 | `gcc.dg/guality/pr36728-4.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 16 y == 2` | `4194368 != 2` |
| `guality-value-mismatch` | 113103 | 359384 | `gcc.dg/guality/pr54200.c  -Og -DPREVENT_OPTIMIZATION  line 20 z == 3` | ` [uninitialized] 3 != 3` |
| `guality-value-mismatch` | 113856 | 375079 | `gcc.dg/guality/pr56154-1.c  -Og -DPREVENT_OPTIMIZATION  line pr56154-1.c:20 x.a == 6` | `4 != 6` |
| `guality-value-mismatch` | 115091 | 340584 | `gcc.dg/guality/pr90074.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 28 c + 1 == 2` | `1 != 2` |
| `guality-value-mismatch` | 115092 | 340574 | `gcc.dg/guality/pr90074.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 28 i + 1 == 8` | `1 != 8` |
| `guality-value-mismatch` | 115150 | 340912 | `gcc.dg/guality/pr90716.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 j + 1 == 9` | `1 != 9` |
| `guality-value-mismatch` | 115555 | 366546 | `gcc.dg/guality/vla-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 sizeof (a) == 6` | `0 != 6` |

#### 3.3.3 `xpass-expected-success`（17 条，按 `SUM-LINE` 升序）

XPASS 不是失败。`LOG-LINE` 指向 `.log` 里那行逐字相同的 `XPASS: …` 判定行。

| CATEGORY | SUM-LINE | LOG-LINE | TESTNAME | 证据原文 |
|---|---|---|---|---|
| `xpass-expected-success` | 111271 | 347879 | `gcc.dg/guality/example.c   -O0  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111273 | 348006 | `gcc.dg/guality/example.c   -O1  -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111287 | 348641 | `gcc.dg/guality/example.c  -Og -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111289 | 348915 | `gcc.dg/guality/guality.c   -O0  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111291 | 348935 | `gcc.dg/guality/guality.c   -O1  -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111293 | 348955 | `gcc.dg/guality/guality.c   -O2  -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111295 | 349035 | `gcc.dg/guality/guality.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111297 | 349055 | `gcc.dg/guality/guality.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111299 | 348975 | `gcc.dg/guality/guality.c   -O3 -g  -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111301 | 348995 | `gcc.dg/guality/guality.c   -Os  -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111303 | 349015 | `gcc.dg/guality/guality.c  -Og -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111325 | 356239 | `gcc.dg/guality/inline-params.c   -O2  -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111327 | 356287 | `gcc.dg/guality/inline-params.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111329 | 356299 | `gcc.dg/guality/inline-params.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111331 | 356251 | `gcc.dg/guality/inline-params.c   -O3 -g  -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 111333 | 356263 | `gcc.dg/guality/inline-params.c   -Os  -DPREVENT_OPTIMIZATION  execution test` | `XPASS: 预期失败却通过（意外成功），不是失败` |
| `xpass-expected-success` | 112411 | 368357 | `gcc.dg/guality/pr41353-1.c  -Og -DPREVENT_OPTIMIZATION  line 28 j == 28 + 37` | `XPASS: 预期失败却通过（意外成功），不是失败` |

#### 3.3.4 与分片态「82 / 9」的差异：逐条解释（不许悄悄改数字）

**结论先说**：`82 / 9` 不是「另一份数据」，而是**工具修正前**的产物。在本 run 的收口 `.sum` 上
把工具的**修正前版本**（`git show 67d079c:tools/sum-fail-triage.sh`）取出来重跑，
得到**逐条完全相同的 82 / 9**；换成仓库当前版本（修正后）重跑，得到 **80 / 11**。
两次运行的差别**只有 2 条**，且都能指到具体的行与机制。

```
# 修正前工具在收口 .sum 上复现「82 / 9」（原始输出 <session>/triage-closed-v1tool.out）
82  guality-optimized-out
17  xpass-expected-success
 9  guality-value-mismatch

# 当前工具在收口 .sum 上得到「80 / 11」（<session>/triage-closed.out）
80  guality-optimized-out
17  xpass-expected-success
11  guality-value-mismatch
```

**逐条差异（`diff` 两个版本的「用例 → 类别」映射，共 108 行，差异恰 2 行）**：

| # | 用例 | 修正前 | 修正后 | 机制（实测行号） |
|---|---|---|---|---|
| 1 | `pr54200.c  -Og … line 20 z == 3` | `guality-optimized-out` | **`guality-value-mismatch`** | 判定行 `gcc.log:359384`，**紧邻上一行**是 ` [uninitialized] 3 != 3`（真值不匹配）；但 ±15 行内 `gcc.log:359375` 有 `Breakpoint 1, foo (z=3, x=<optimized out>, b=1)` —— 修正前「optimized-out 优先级固定最高」，这条**同一条 GDB 会话里另一个变量**的 marker 抢走了归类 |
| 2 | `vla-1.c   -O2 -flto … line 17 sizeof (a) == 6` | `guality-optimized-out` | **`guality-value-mismatch`** | 判定行 `gcc.log:366547`（锚点 `366546` 的上一行是 `0 != 6`）；±15 行内 `366552 / 366554 / 366556` 的 `<optimized out>` 属于**紧接其后的另一个判定**（`line 24 i == 5`，`gcc.log:366557` 是它的 FAIL 行）—— 窗口越界取到了下一条用例的证据 |

两个差异**都是工具 bug 的症状，不是数据变化**：

- 修正前判据是「固定优先级 optimized-out > diag > timeout，且取窗口内**最后**一个 marker」，
  所以只要有别人的 `<optimized out>` 落进 ±15 行，它就赢；
- 修正后是「**判定行紧邻上一行**若是 `<实际> != <期望>`（且非 `<optimized out>`）→ value-mismatch」
  优先，其次才按**距离最近**的 marker 归类。

`80 + 11 = 82 + 9 = 91`，`no-evidence` 与 `excess-errors-diag` 两边都是 **0** ——
**总数、结论（真实语义回归 = 0）都不变**，变的只是这 2 条落在哪一类。

**同时必须点名**：briefing 里的 `82 / 9` 与上一版（分片态）的 `80 / 11` 也不是两次采样差异 ——
上一版用的是**修正后**工具（`ALLOW_PARTIAL=1`，分片态），briefing 抄的是**修正前**数字。
本 run 在**收口态**独立复算，得到 **80 / 11**，与修正后工具的分片态结果**逐条相同**：

```
# 分片态（上一 run 保全的 1440-shard-categories.txt，修正后工具）vs 收口态（本 run）
diff <(用例 → 类别, 分片态 108 行) <(用例 → 类别, 收口态 108 行)   → 无输出 = IDENTICAL
```

**⇒ 分片态与收口态的类别归属零差异；`82 / 9` 是旧工具的残留数字。**

#### 3.3.5 跨版本对照（收口态重算，15.3.0 为已收口基准）

| 对照 | 实测 |
|---|---|
| `grep -c '^FAIL'` | 14.4.0 **91** / 15.3.0 **86** |
| 逐条字符串共有 | **81** |
| 仅 14.4.0 有 | **10** 条（`pr54200.c -Og` 1、`pr90074.c` 2、`pr90716.c` 1、`sra-1.c` 4、`vla-1.c` 2） |
| 仅 15.3.0 有 | **5** 条（`loop-1.c line 20 i == 1` × 4 + `gcc.dg/sarif-output/bad-pragma.c` 的 pytest 判定 1） |
| `^XPASS` 逐条字符串 | **IDENTICAL**（17 条，`diff` 无输出） |
| 非 guality 的 FAIL（14.4.0） | **0**（`grep '^FAIL' \| grep -vc 'gcc.dg/guality'`） |
| 优化级分布（14.4.0 的 91 条） | `-O2` 55 / `-O3` 20 / `-Og` 14 / `-Os` 2 / **`-O0`·`-O1` 各 0** |

上一版的「仅 15.3.0 有 4 条」是**只比 guality 子集**的口径；本 run 拿 15.3.0 的**全部 86 条**
去比，多出来的第 5 条是 `sarif-output/bad-pragma.c` 的 pytest 判定 ——
**14.4.0 的 `gcc.sum` 里没有这条判定**（`grep -c 'bad-pragma.c bad-pragma.py'` → 0），
即该 pytest 用例在 14.4.0 这一轮没有被判定成 FAIL，不是差异消失。

#### 3.3.6 本节的复算命令（只读；全部可逐条重跑）

```bash
B=/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite
S=$B/gcc/gcc.sum; L=$B/gcc/gcc.log

# 1) 是否真收口（必须是 5，且含 unexpected failures）
grep -c '^# of' $S ; grep '^# of' $S

# 2) 官方行 vs 正文复算（必须逐项相等）
for k in 'expected passes' 'unexpected failures' 'unexpected successes' \
         'expected failures' 'unsupported tests'; do
  printf '%-24s %s\n' "$k" "$(grep -m1 "^# of $k" $S | awk '{print $NF}')"; done
grep -c '^PASS' $S; grep -c '^FAIL' $S; grep -c '^XPASS' $S; grep -c '^XFAIL' $S

# 3) 出表（不传 ALLOW_PARTIAL；exit 0 才算成功）
tools/sum-fail-triage.sh $S $L gcc-14.4.0-check-gcc-c > /tmp/triage.out; echo "exit=$?"
sed -n '/## 3. 类别合计/,$p' /tmp/triage.out

# 4) 三类自一致核对（SUM-LINE 回读 / LOG-LINE 回读）
#    本节表里每行的 SUM-LINE 回读 == TESTNAME；11 条 value-mismatch 的 LOG-LINE 回读 == EVIDENCE
awk 'NR>1 && NF>=5{print $2"\t"$4}' /tmp/triage.out   # 按行号回读 $S 比对
awk 'NR>1 && $1=="guality-value-mismatch"{print $3}' /tmp/triage.out | while read n; do sed -n "${n}p" $L; done

# 5) 82/9 的来历（修正前工具 = git 历史版本）
git show 67d079c:tools/sum-fail-triage.sh > /tmp/v1.sh && chmod +x /tmp/v1.sh
/tmp/v1.sh $S $L gcc-14.4.0-v1 | sed -n '/## 3. 类别合计/,/真实语义/p'   # 期望 82 / 17 / 9

# 6) 分片态 vs 收口态类别零差异
#    分片态映射取自 <session>/1440-shard-categories.txt（上一 run 保全），与 /tmp/triage.out 的映射 diff → 无输出

# 7) 跨版本
B15=/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite
comm -12 <(grep '^FAIL' $S | sed 's/^FAIL: //' | sort) <(grep '^FAIL' $B15/gcc/gcc.sum | sed 's/^FAIL: //' | sort) | wc -l   # 81
diff <(grep '^XPASS' $B15/gcc/gcc.sum | sed 's/^XPASS: //' | sort) \
     <(grep '^XPASS' $S          | sed 's/^XPASS: //' | sort)                                  # 期望：无输出

# 8) 证据窗稳健性
WIN=15 tools/sum-fail-triage.sh $S $L x | sed -n '/## 3. 类别合计/,/真实语义/p'
WIN=40 tools/sum-fail-triage.sh $S $L x | sed -n '/## 3. 类别合计/,/真实语义/p'   # 必须完全一致
```


#### 3.3.7 工具修正记录（`82/9` → `80/11` 的根因，必须披露不许悄悄改）

本文件第一版写的是 `82 guality-optimized-out / 9 guality-value-mismatch`。总数与结论都没变
（80+11 = 82+9 = 91，`no-evidence` 与 `excess-errors-diag` 都是 0），差的是**工具自身修了 3 个 bug**：

| # | 工具原来的错 | 症状 | 修法 |
|---|---|---|---|
| 1 | 判据用**固定优先级**（optimized-out > diag > timeout），且窗口内取**最后**一个 marker | ±15 行窗口里属于**别的用例**的 marker 会抢走归类 | 改成「窗口内**距离最近**的 marker 胜出」，距离相同才按优先级 |
| 2 | 距离计算用**有符号差** `a-o` | marker 在判定行**之后**（如 `<optimized out>` 印在 `FAIL:` 下面一行）时差为负，被误判成最近 | 取绝对值 `\|a-o\|` |
| 3 | `PREV` 取的是「上一个**非空**行」 | 中间隔了空行就取不到 `<值> != <期望>`，掉进 `no-evidence` | 改成真正紧邻的上一行（含空行） |

发现方式：造了一份 **4 条判定的合成 `.sum`/`.log`**（每种类别一条：optimized-out / timeout /
value-mismatch / excess-errors-diag，行距故意拉开 20 行），答案事先写死。第一版工具跑出来
`value-mismatch` 那条落了 `no-evidence`、`excess-errors-diag` 那条落了 `value-mismatch` —— **4 条里错 2 条**。
修完后 **4/4 全对**（原始输出保全在上一 run 的 `<session>/selftest-synthetic.txt`）。

**教训（本文件最值钱的一条）**：用历史数据自测只能证明工具「没崩」，不能证明它「判对」。
历史数据的"预期结果"本身也是工具算的 —— 用自己验自己。必须另造一份**答案已知**的合成样本。

修完对 15.3.0 的结论**零变化**（78/17/7/1，`WIN=15` 与 `WIN=40` 两次结果完全一致，
见 §二.1 的稳健性说明）；本 run 在 14.4.0 **收口态**上复验，`WIN=15` 与 `WIN=40` 也完全一致
（80 / 17 / 11）。**§3.3.4 给出了这 2 条差异的逐条行号归属。**

### 3.4 速率与 ETA（实测速率；结论是「推算不可靠，且会超出预算」）

**五次采样，速率在 347–2121 PASS/min 之间摆动（6 倍）**——这是本 run 最该记录的实测矛盾：

| 区间 | dt | ΔPASS | rate | 当时在跑什么 |
|---|---|---|---|---|
| `22:30:22 → 22:32:22` | 120s | 3059 | **1529/min** | `dg-torture` / `tree-ssa`（纯编译项） |
| `22:33:54 → 22:35:28` | 90s | 521 | **347/min** | `gcc.dg/vect/tsvc/*`（编译+链接+执行） |
| `22:36:24 → 22:38:04` | 100s | 2510 | **1506/min** | 回到纯编译项 |
| `22:45:10 → 22:46:13` | 115s | 676 | **353/min** | `gcc.target/i386/*`（开始） |
| `22:46:17 → 22:47:57` | 100s | 610 | **366/min** | 全是 `gcc.target/i386/avx2-*` |

低速率段与用例类型一一对应：需要「编译+链接+执行」的用例（tsvc、`i386/*` 的
`execution test`）PASS 产出比 `dg-torture` 那种纯编译判定低 4–6 倍。

**关键结构事实（决定 ETA）**：`i386.exp` 在 15.3.0 里贡献 **27590 PASS**（本套件最大的一项），
而 14.4.0 到 `22:47:57` 只跑了 **2622** 条（`grep -h '^PASS' gcc*/gcc.sum | grep -c 'gcc.target/i386/'`）
—— 也就是说**剩余约 3.6 万 PASS 里还有约 2.5 万是这个慢段的 `i386.exp`**。

**推算（标注：推算，按刚实测的 366/min）**：
`209377 − 173118 = 36259` ÷ 366 ≈ **99 min**，即约 **00:27 收口**。

**结论：`check-gcc-c` 不会在本会话预算内收口。** 这不是估算误差，是结构决定的：
- 乐观段（2200/min）只在纯编译项上成立，而那些项**已经跑完了**；
- 剩下的绝大头是 `i386.exp` 这一个慢 `.exp`，实测只能给 353–366/min；
- 就算按全程 1500/min（本 run 从未在 `i386` 段见到），也需 `36259/1500 ≈ 24 min`，
  而 `22:47:57 + 24 min = 23:12`，与会话到期（约 23:20）只差 8 分钟余量，**没有任何容错空间**。

链本身完全健康（`NRestarts=0`，四份分片 mtime 每秒更新，进度单调）——**不确定性全部来自
用例构成，不来自链**。这段话是 `22:47` 的判断；**收口实际发生在 `23:19:30`**（比此处的
乐观推算 `00:27` 早约 68 分钟，也比「全程 1500/min」的乐观段 `23:12` 只晚 7.5 分钟）——
即：**线性外推在本例里高估了耗时**，因为 `i386.exp` 段的实际速率高于 `22:47` 那两次采样。
**结论：ETA 推算一律只作区间，不作承诺；真正的判据是 §3.1 的三条收口证据。**

---

## 四、`check-gcc-c++` 与 `check-target-libstdc++-v3`：本 run 收尾时的实况

`check-gcc-c` 已在 `23:19:30` 收口（§3.1 / §3.3），链随即进入第 2 套件 —— 但只进了几分钟。
**实测（`2026-12-08 23:27:29`）**：

| 套件 | 实况 | 判据 |
|---|---|---|
| `check-gcc-c++` | **刚启动、未收口** | `g++/g++.sum` 存在（165 599 B），`grep -c '^PASS'` = **1825**，`grep -c '^# of'` = **0**；`g++1/ g++2/ g++3/ g++-parallel/` 四份分片目录都在 |
| `check-target-libstdc++-v3` | **尚未开始** | `x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.{sum,log}` 不存在；`wrk/chain.log` 只有 `suite=gcc` 一行收尾 |

**15.3.0 的同套件基准（已收口，可作为进度分母）**：`# of expected passes 243589`、
`# of unexpected failures 1`、`# of expected failures 2283`、`# of unsupported tests 1541`。
14.4.0 的 1825 / 243589 ≈ **0.75%** —— 与本 run 无关，它由链的串行结构决定
（`wrk/gcc14-check.sh` 里 `run gcc` → `run gpp` → `run libstdc++` 阻塞串行）。
**结论：`g++` 与 `libstdc++` 的逐 FAIL 表不在本 run 的能力范围内**，由 §五 的第 2、3 项接手。

上一版这一节写的「`g++/testsuite` 目录都不存在 / `run()` 一条 `.meta` 都没有」是 `22:51` 的实况，
**现在已被链的真实进度推翻**（`gcc.meta` 于 `23:19` 写出、`g++.sum` 于 `23:27` 出现）。
保留这条修正记录，是为了说明「本 run 拿不到 `g++` 数据」在 `22:51` 与 `23:27` 是**两个不同的理由**：
前者是「命令尚未执行」，后者是「刚执行 0.75%」。

---

## 五、有序后续任务（已按依赖顺序入库，严格串行）

三项已按「必须运行的先后」提交进任务队列，后一项挂在前一项上
（`parent_task_id` 链），因此不会并行抢 CPU：

| # | task id | 内容 | 触发条件 | 本 run 结束时的状态 |
|---|---|---|---|---|
| 1 | `01a25620-be5f-7234-8054-b8974514fcd1` | `check-gcc-c` 收口后用 `tools/sum-fail-triage.sh`（**不传** `ALLOW_PARTIAL`）把分片类别换成**可引用的行号** | `gcc/testsuite/gcc/gcc.sum` 出现 `# of unexpected failures` | **本 run 已完成**（§3.3，91 FAIL + 17 XPASS 全表可引用） |
| 2 | `01a25620-e49c-7ee0-a453-fe8b1544a60e` | `check-gcc-c++` 收口后同法归类，填本文件 §六 的 g++ 子节 | `gcc/testsuite/g++/g++.sum` 含汇总行 | 触发条件未到（`grep -c '^# of'` = 0，PASS 1825） |
| 3 | `01a25620-ff2b-7cac-84bb-77dbe65063d9` | `check-target-libstdc++-v3` 收口后归类；对「`Excess errors` 为空 + 只有 `exit status is 1`」的条目**必须串行单跑**取证，再判定是超时还是真回归 | `libstdc++.sum` 含汇总行 | 触发条件未到（文件不存在） |

每个子任务的 payload 里都写明了：如何确认**真收口**（§3.1 的三条判据，不是只看
`grep -c '^# of'`）、如何交叉复算（`# of` 与 `grep -c '^PASS'` 必须相等）、15.3.0 的对照基准数字、
以及「未收口则如实记录并重新入队，不许伪造行号」。

**禁止**（对后续任务同样生效）：不要 kill 链、不要重跑已完成的套件（`NRestarts=0`）、
不要为了加速加并发（8 核）。

## 五点五、怎么复算本文件的每一个数字

全部命令都是只读的，任何人可以逐条复现。`B14=/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite`，
`B15=/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite`，`R15=/mnt/sda1/gccdev/gccs-build/15.3.0`。
（注意 `B15` 已含 `gcc/testsuite`，别重复拼接——本 run 第一版复算块就拼错了。）

```bash
# 1) 14.4.0 是否已收口（收口后是 5；§3.1 给了三条更硬的判据）
grep -c '^# of' $B14/gcc/gcc.sum
grep '^# of' $B14/gcc/gcc.sum

# 2) 14.4.0 收口后的 PASS / FAIL / XPASS
#    ⚠ 收口后分片 gcc1..3 已被删除，`gcc*/gcc.sum` 只匹配到 gcc/gcc.sum 一份——
#      分片态下这条 glob 是「四份相加」，收口态下是「单份」，两种口径不能混用。
grep -h -c '^PASS'    $B14/gcc*/gcc.sum | paste -sd+ | bc    # 197990
grep -h    '^FAIL'    $B14/gcc*/gcc.sum | wc -l              # 91
grep -h    '^XPASS'   $B14/gcc*/gcc.sum | wc -l              # 17

# 3) 91 条 FAIL 有几条不是 guality（§3.3.5 的「0」）
grep -h '^FAIL' $B14/gcc*/gcc.sum | grep -vc 'gcc.dg/guality'

# 4) §3.3 的收口态类别合计（**不传** ALLOW_PARTIAL；exit 0 才算成功）
tools/sum-fail-triage.sh $B14/gcc/gcc.sum $B14/gcc/gcc.log gcc-14.4.0-check-gcc-c \
  | sed -n '/## 3. 类别合计/,/真实语义/p'                    # 期望 80 / 17 / 11

# 4b) §3.3.4 的「82/9 是修正前工具的数字」：取 git 历史版本在同一份收口 .sum 上重跑
git show 67d079c:tools/sum-fail-triage.sh > /tmp/v1.sh && chmod +x /tmp/v1.sh
/tmp/v1.sh $B14/gcc/gcc.sum $B14/gcc/gcc.log v1 \
  | sed -n '/## 3. 类别合计/,/真实语义/p'                    # 期望 82 / 17 / 9

# 4c) §3.3 的三条自一致核对：SUM-LINE / LOG-LINE 回读
tools/sum-fail-triage.sh $B14/gcc/gcc.sum $B14/gcc/gcc.log x > /tmp/t.out
#    SUM-LINE 回读 == TESTNAME（108/108）
awk -F'\t' 'NR>1 && NF>=5{print $2"\t"$4}' /tmp/t.out | while IFS=$'\t' read -r n t; do
  [ "$(sed -n "${n}p" $B14/gcc/gcc.sum)" = "$t" ] || echo "SUM MISMATCH $n"; done
#    value-mismatch 的 LOG-LINE 回读 == EVIDENCE（11/11）
awk -F'\t' '$1=="guality-value-mismatch"{print $3"\t"$5}' /tmp/t.out | while IFS=$'\t' read -r n e; do
  [ "$(sed -n "${n}p" $B14/gcc/gcc.log)" = "$e" ] || echo "LOG MISMATCH $n"; done

# 5) §二 的 15.3.0 自测（已收口，行号可引用）
tools/sum-fail-triage.sh $B15/gcc/gcc.sum $B15/gcc/gcc.log gcc-15.3.0
tools/sum-fail-triage.sh $B15/g++/g++.sum  $B15/g++/g++.log  g++-15.3.0
L=$R15/x86_64-pc-linux-gnu/libstdc++-v3/testsuite
tools/sum-fail-triage.sh $L/libstdc++.sum $L/libstdc++.log libstdc++-15.3.0

# 6) §3.3.5 的 XPASS 逐条相同
diff <(grep '^XPASS' $B15/gcc/gcc.sum | sed 's/^XPASS: //' | sort) \
     <(grep -h '^XPASS' $B14/gcc*/gcc.sum | sed 's/^XPASS: //' | sort)   # 期望：无输出

# 7) §3.3.5 的跨版本 FAIL 对照（91 vs 86，共有 81）
comm -12 <(grep -h '^FAIL' $B14/gcc*/gcc.sum | sed 's/^FAIL: //' | sort) \
         <(grep '^FAIL' $B15/gcc/gcc.sum      | sed 's/^FAIL: //' | sort) | wc -l   # 81

# 8) §四 的「第 2/3 套件实况」（本 run 收尾时刻：g++ 刚启动、libstdc++ 未开始）
grep -c '^PASS' /mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/g++/g++.sum      # 1825
grep -c '^# of' /mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/g++/g++.sum      # 0
ls /mnt/sda1/gccdev/gccs-build/14.4.0/x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.*  # 期望：无
cat /home/nick/.gopi/sessions/01a251c5-702c-79f0-a3c7-abf211422f25/wrk/chain.log   # 现应为 cleaned + suite=gcc 两行

# 9) 证据窗稳健性（§3.3 末尾的声明）
for w in 15 40; do WIN=$w tools/sum-fail-triage.sh $B14/gcc/gcc.sum $B14/gcc/gcc.log x \
  | sed -n '/## 3. 类别合计/,/真实语义/p'; done    # 两次必须完全一致
```

**现在唯一不可复算的东西**：分片阶段的 `LOG-LINE`（`ALLOW_PARTIAL=1` 下工具仍会打印，
但合并后失效）。§3.3 起引用的全部行号都是**收口 `.sum`/`.log` 的行号**，可逐条回读验证
（第 4c 条给了回读脚本，108/108 + 11/11 全通过）。分片阶段的证据原文另外保全在
`<session>/1440-shard-judgement-lines.txt` 与 `<session>/1440-shard-log-windows.txt`
（上一 run，不可再生：分片 `.log` 在合并时被 `dg-extract-results.sh -L` 整体重写）。

---

## 六、`g++` / `libstdc++` 归类（待后续任务追加）

（本节由后续子任务填写，方法同 §一，工具同 `tools/sum-fail-triage.sh`。）
