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
| `check-gcc-c++` | **已收口**（`2026-12-09 00:31`，`# of` **4** 行，含 `# of unexpected failures 1`） | **1** | 1 `guality-optimized-out` / 0 诊断类 / 0 超时 / 0 `no-evidence` | **0**（**§6.9.3 逐条表**，行号可引用） |
| `check-target-libstdc++-v3` | **已收口**（`2026-12-09 04:32:16`，`runtest completed at` 在 `.log:107256`；`# of` **3** 行——零失败的类不写行，见 §6.7） | **0** | 空集（`grep -c '^FAIL'` = 0，§6.3） | **0**（§6.6） |

**结论句**：`check-gcc-c` **已收口**，**91 个 FAIL / 真实语义回归 = 0**，且每条的
`CATEGORY` + `SUM-LINE` + `LOG-LINE` + 证据原文现在**都可引用**（§3.3，108 行逐条表）；
`libstdc++` 亦**已收口**，**0 个 FAIL / 真实语义回归 = 0**（§六）；
`g++` 亦**已收口**，**1 个 FAIL / 真实语义回归 = 0**（**§6.9**，`g++.sum:220722` /
证据 `g++.log:603968` 逐字 `<optimized out> != 40`，与 15.3.0 的 `g++.sum:199199` 是同一条）。

⚠ **并行行 `01a25620-e49c` 从未交付**（`git branch -a --list '*01a25620*'` 无输出，
本文件在这一版之前没有任何 g++ 逐条归类）。`g++` 的归类在 §6.9 由本 run
（任务 `01a2564c-115e-7132-8fd6-f223185d60a1`）补齐 —— 上面 `check-gcc-c++` 那一行
（此前写「`# of` 5 行 / 待该行给出 / 待该行」）已按实测改为 4 行与 0，§一~§五 未动。

⚠ 上表 `g++`/`libstdc++` 两行在本文档早前版本里是「未收口 / 无数据」——那是 `23:27:29` 的实况，
链在 `2026-12-09T04:32:22+08:00` 才 `done`（`wrk/chain.log`）。此处按最新实测改写，不改动 §四
（§四 是那个时刻的过程记录，保留不动）。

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
| 3 | `01a25620-ff2b-7cac-84bb-77dbe65063d9` | `check-target-libstdc++-v3` 收口后归类；对「`Excess errors` 为空 + 只有 `exit status is 1`」的条目**必须串行单跑**取证，再判定是超时还是真回归 | `libstdc++.sum` 含汇总行 | **本文档本次已完成**（§六，0 条 FAIL，故无条目需单跑） |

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

## 六、`g++` / `libstdc++` 归类

**本节范围**：只写第 3 套件 `check-target-libstdc++-v3`（`libstdc++`）。
第 2 套件 `check-gcc-c++` 由并行行 `01a25620-e49c-7ee0-a453-fe8b1544a60e` 负责，
本 run 只做一次交叉核对并留下实测指针，**不重复归类**：

```
$ grep -n '^# of' /mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/g++/g++.sum
273537:# of expected passes		259420
273538:# of unexpected failures	1
273539:# of expected failures		2801
273540:# of unsupported tests		11244
$ wc -l .../g++/g++.sum → 273542
```
（`grep -c '^PASS'` = 259420、`grep -c '^FAIL'` = 1，与官方行一致；那条 FAIL 在
`g++.sum:220722`，`g++.dg/guality/pr55665.C … line 23 p == 40`，属 §一 的 guality 类。
**它的逐条归属不属本节**。）

**采集时刻**：`2026-12-09T04:32:17+08:00`（两份文件的 mtime 由两次相隔 20 秒的 `stat` 确认已停止变化：
`1796761937 1675699` 两次相同）。链 `gopi-gcc14-check` 此后 `inactive`、`NRestarts=0`、
`ExecMainStatus=0`，`pgrep -af 'runtest|check-target-libstdc'` 无匹配 —— 取证时不与任何进程抢资源。

`B14=/mnt/sda1/gccdev/gccs-build/14.4.0/x86_64-pc-linux-gnu/libstdc++-v3/testsuite`，
`B15=/mnt/sda1/gccdev/gccs-build/15.3.0/x86_64-pc-linux-gnu/libstdc++-v3/testsuite`。

### 6.1 套件收口证据（三条独立判据，全部实测）

| # | 判据 | 实测输出 | 结论 |
|---|---|---|---|
| 1 | `.log` 末尾的 `runtest completed at` | `107256:runtest completed at Wed Dec  9 04:32:16 2026`（且它是全文件**最后一行**，`wc -l` = 107256） | ✓ 真的跑到了结尾 |
| 2 | 完整 `=== libstdc++ Summary ===` 块 | `.sum:20089` 与 `.log:107251` 各有该头行；其后 `.sum` 三行计数（20091–20093）、`.log` 三行计数（107253–107255） | ✓ 汇总真的写出 |
| 3 | 链 driver 自己写的收尾行 | `wrk/chain.log`：`suite=libstdc++ rc=0 secs=14469 sum=… sum_bytes=1675699 summary_line=0`，紧随 `done 2026-12-09T04:32:22+08:00` | ✓ `rc=0`，套件跑完 |

**外加两条排除「并行分片」的判据**（这是 §3.1 教训的直接应用，因为 libstdc++ 这套件
在 GCC 里同样是 `-j4` 分片跑的）：

```
$ grep -c '^Test run by' $B14/libstdc++.sum  → 1
$ grep -c '^Test run by' $B14/libstdc++.log  → 1        # 单次 runtest，不是四分片
$ ls -d $B14/libstdc++*/ $B14/libstdc++-parallel         # 无任何分片目录
$ ls $B14/libstdc++.sum* $B14/libstdc++.log*             # 只有 libstdc++.sum / libstdc++.log
```
即：**本文件引用的每一个行号都是合并后的最终 `.sum`/`.log` 行号，不会因合并失效**。

### 6.2 官方计数行 vs 正文复算（读者可逐条重算）

```
$ grep -n '^# of' $B14/libstdc++.sum
20091:# of expected passes		19562
20092:# of expected failures		127
20093:# of unsupported tests		385
```
`.sum` 只有 **三** 行 `# of`（不是五行）。逐类计数：

| 判定 | `grep -c '^<TAG>'` | 官方计数行 |
|---|---|---|
| `PASS` | **19562** | `# of expected passes 19562` ✓ |
| `XFAIL` | **127** | `# of expected failures 127` ✓ |
| `UNSUPPORTED` | **385** | `# of unsupported tests 385` ✓ |
| `FAIL` | **0** | 无 `# of unexpected failures` 行（见 §6.7） |
| `XPASS` | **0** | 无 `# of unexpected successes` 行（见 §6.7） |
| `UNRESOLVED` | **0** | 无 `# of unresolved testcases` 行（见 §6.7） |
| `UNTESTED` / `KFAIL` | **0** / **0** | 无对应行 |

**总数闭合**：`19562 + 127 + 385 = 20074`，与
`grep -cE '^(PASS|FAIL|XFAIL|XPASS|UNRESOLVED|UNSUPPORTED|UNTESTED|KFAIL):'` = **20074** 相等
（`.sum` 共 20093 行 = 20074 判定行 + 19 行头部/分段/汇总行）。

**按 `.exp` 分段（`Running … .exp ...` 之间的判定行）逐段也闭合**：

| 段（`.sum` 行区间） | `.exp` | PASS | XFAIL | UNSUPPORTED | FAIL |
|---|---|---|---|---|---|
| `L10–L11` | `libstdc++-abi/abi.exp` | 1 | 0 | 0 | 0 |
| `L12–L19119` | `libstdc++-dg/conformance.exp` | 18596 | 127 | 385 | **0** |
| `L19120–L19904` | `libstdc++-prettyprinters/prettyprinters.exp` | 784 | 0 | 0 | **0** |
| `L19905–L20093` | `libstdc++-xmethods/xmethods.exp` | 181 | 0 | 0 | **0** |
| 合计 | | **19562** | **127** | **385** | **0** |

`1 + 18596 + 784 + 181 = 19562` ✓。

**⚠ 一条复算陷阱（本 run 自己踩到，必须写下来）**：`grep -ci 'fail' $B14/libstdc++.sum` 得
**182**，看上去像"182 条失败"。实际拆解：127 条是 `^XFAIL`（期望失败＝通过）、
54 条是**用例名字里带 `fail` 的 `^PASS`**（如 `…/fail.cc`、`failbit` 类用例）、
1 条是汇总行本身 `# of expected failures 127`。**所以「数 FAIL」只能用锚定的 `grep -c '^FAIL'`**，
宽松大小写匹配会凭空造出 182 条失败。这条已并入 §一 的方法。

### 6.3 逐条归类表

**本轮条目数 = 0，因此表体为空。** 归类的定义域（"每一条 FAIL"）本身是空集，这不是"没查"，
下面是空集的证明命令与其真实输出：

```
$ grep -c '^FAIL' $B14/libstdc++.sum
0
$ grep -n '^FAIL' $B14/libstdc++.sum
$ echo "exit=$?"
exit=1                     # grep 无匹配的标准退出码，且无任何输出行
```

| # | 用例 | 类别 | 证据 |
|---|---|---|---|
| — | **（空集：0 条）** | — | 上两条命令；`grep -c '^FAIL'` = 0 且 `grep -n '^FAIL'` 无输出、exit=1 |

**为什么不需要「串行单跑取证」**：§一 与任务约束都要求「对 `(test for excess errors)` +
`compilation failed to produce executable` 这类可疑条目回 `.log` 取证据并串行单跑」——
这条规矩的触发条件是**存在可疑 FAIL 条目**。本轮 `UNRESOLVED` 也是 0
（`grep -c '^UNRESOLVED'` = 0），"compilation failed to produce executable" 一条都不存在，
所以**没有需要单跑取证的条目**；空集不需要取证，只需要证明它是空集（上面两行即是）。

### 6.4 `WARNING: program timed out` 计数

```
$ grep -c 'WARNING: program timed out' $B14/libstdc++.log
0
$ grep -n 'WARNING:' $B14/libstdc++.log ; echo "exit=$?"
exit=1                     # 连小写形式的 0 条之外，大写 WARNING 一条都没有
```
交叉核对：`grep -c 'WARNING'` = **0**；`grep -o 'WARNING: [A-Za-z0-9 _-]*'` 输出为空。
（做对照：同一台机器上 15.3.0 的同一套件 `.log` 里 `grep -c 'WARNING: program timed out'` = **4**，
所以这条 grep 本身不是哑的 —— 见 §6.5。）

日志里的 `Execution timeout is: 300` 出现 **6107** 次，即"每个用例都有 300 秒超时预算"，
**但没有一次真的用满**：这就是 0 条 timeout 的语义。

### 6.5 与 15.3.0 基准的差异（逐条点名，不概括）

15.3.0 的同套件基数是「4 unexpected failures / 4 unresolved」，按 §2.3 已实测定性为
**全部 timeout-killed**。这里把它和 14.4.0 并排，逐条对上：

| 项 | 15.3.0（基准） | 14.4.0（本轮） | 判读 |
|---|---|---|---|
| `# of unexpected failures` | **4**（`.sum:20698`） | **0**（无此行） | 14.4.0 少 4 |
| `# of unresolved testcases` | **4**（`.sum:20700`） | **0**（无此行） | 14.4.0 少 4 |
| `WARNING: program timed out` | **4**（`.log:23349 / 53578 / 83299 / 96803`） | **0** | 少 4，与上面的 4+4 一一对应 |
| 失败用例集合 | 4 个 `28_regex` 用例（各 1 条 FAIL + 1 条 UNRESOLVED） | **同为这 4 个用例，全部 PASS** | 见下 |

15.3.0 的 4 条 FAIL 与其 UNRESOLVED（`.sum` 行号）：

```
14283:FAIL: 28_regex/algorithms/regex_match/basic/string_range_01_03.cc  -std=gnu++17 (test for excess errors)
14284:UNRESOLVED: … basic/string_range_01_03.cc  -std=gnu++17 compilation failed to produce executable
14302:FAIL: 28_regex/algorithms/regex_match/ecma/char/anymatcher.cc  -std=gnu++17 (test for excess errors)
14303:UNRESOLVED: … ecma/char/anymatcher.cc  -std=gnu++17 compilation failed to produce executable
14315:FAIL: 28_regex/algorithms/regex_match/ecma/char/ungreedy.cc  -std=gnu++17 (test for excess errors)
14316:UNRESOLVED: … ecma/char/ungreedy.cc  -std=gnu++17 compilation failed to produce executable
14336:FAIL: 28_regex/algorithms/regex_match/extended/string_range_01_03.cc  -std=gnu++17 (test for excess errors)
14337:UNRESOLVED: … extended/string_range_01_03.cc  -std=gnu++17 compilation failed to produce executable
```

每条的 `.log` 成因（timeout 行 → 判定行，上下文三行逐字）：

```
[log:23349]  WARNING: program timed out / compiler exited with status 1 / FAIL: … anymatcher.cc …
[log:53578]  WARNING: program timed out / compiler exited with status 1 / FAIL: … basic/string_range_01_03.cc …
[log:83299]  WARNING: program timed out / compiler exited with status 1 / FAIL: … extended/string_range_01_03.cc …
[log:96803]  WARNING: program timed out / compiler exited with status 1 / FAIL: … ungreedy.cc …
```
即：**`Excess errors:` 后面是空的**——因为编译根本没跑完，是被 300 秒超时掐掉的。这正是
§一 说的"`Excess errors` 为空 + 只有 exit status 1 ⇒ 先怀疑超时"那条判据的原始出处。

**同样 4 个用例在 14.4.0 上是 PASS**（`.sum` 与 `.log` 行号都给）：

| 用例 | 14.4.0 `.sum` | 14.4.0 `.log` |
|---|---|---|
| `basic/string_range_01_03.cc  -std=gnu++17` | `13828` PASS excess errors / `13829` PASS execution | `95054` / `95058` |
| `ecma/char/anymatcher.cc  -std=gnu++17` | `13846` / `13847` | `69669` / `69673` |
| `ecma/char/ungreedy.cc  -std=gnu++17` | `13858` / `13859` | `69723` / `69727` |
| `extended/string_range_01_03.cc  -std=gnu++17` | `13878` / `13879` | `44052` / `44056` |

**判读（严格）**：15.3.0 的那 4+4 是**本机资源/超时现象**，不是 15.3.0 的语义缺陷；
14.4.0 这 4 个用例全 PASS 只是"这次没被掐"。两版**不能**由这一项推出"14.4.0 比 15.3.0 更正确"。
**诚实边界**：本 run **没有**按 §2.3 的承诺去串行单跑 15.3.0 那 4 个用例（那属 15.3.0 的历史数据，
不是本轮交付面，且会与已完成链抢 CPU）。因此 15.3.0 侧的定性依据仍只有
"`Excess errors:` 为空 + `WARNING: program timed out` 在其前一行"这两条 `.log` 证据；
上文"14.4.0 同用例 PASS"是**旁证**，不是 15.3.0 单跑的替代品。

**PASS 总量不可直接相减**：14.4.0 `# of expected passes` **19562**，15.3.0 **20153**（差 591）。
这**不是**质量差，两版的测试源集本身不同（实测：两棵源码树的 `libstdc++-v3/testsuite` 下 `.cc`
文件数 **9587 vs 9753**；`17_intro/headers/` 子目录集合 14.4.0 有 `c++2020`、15.3.0 没有；
按"判定行名去掉 `-std=` 后去重"，两版共有 17332 条、仅 14.4.0 有 116 条、仅 15.3.0 有 510 条）。
**这是推算**：差 591 的具体构成（各用例 `-std=` 变体数不同 + 测试源增删）未逐条归因，本 run 不做此结论，
只声明"总量差异不可用作质量判据"。**两版跑的是同一 4 个 `.exp`**（`diff` 无输出，实测）。

### 6.6 结论句

> **`check-target-libstdc++-v3`（GCC 14.4.0）真实语义回归 = 0。**

依据（全部为上面已贴出的实测，无外推）：
`# of unexpected failures` 无此行（即 0）、`grep -c '^FAIL'` = 0、
`grep -c '^UNRESOLVED'` = 0、`grep -c 'WARNING: program timed out'` = 0、
`grep -c '^XPASS'` = 0；且 19562 / 127 / 385 三行官方计数与正文逐类复算完全一致；
`runtest completed at` 在 `.log:107256`（文件最后一行），汇总块两侧齐全。

### 6.7 判据纠正：**DejaGnu 零计数行省略** —— `summary_line=0` 是判据缺陷，不是未收口

**被纠正的判据**（它同时存在于三处，其中两处是本项目自己写的工具／脚本，必须点名）：

1. 本次任务的 briefing：把「`.sum` 必须含 `# of unexpected failures`」当作收口判据；
2. `wrk/gcc14-check.sh:28`：
   `has_done=0; [ -f "$sum" ] && grep -q '# of unexpected failures' "$sum" && has_done=1`
   —— 这就是 `chain.log` 里 libstdc++ 那行 `summary_line=0` 的**唯一来源**；
3. `tools/sum-fail-triage.sh:38–45`：无条件把"没有该行"判成"未收口的并行分片"并 `exit 3`。
   实测（本 run 现场跑一次）：
   ```
   $ tools/sum-fail-triage.sh $B14/libstdc++.sum $B14/libstdc++.log libstdc++-14.4.0
   FATAL: …/libstdc++.sum 没有 '# of unexpected failures' 汇总行 —— 这是未收口的并行分片，
          合并时行号会全部失效，不可引用（确需只取类别请传 ALLOW_PARTIAL=1）
   # 退出码 3
   ```
   它对一份**已收口、单次 runtest、行号完全可引用**的 `.sum` 给出了错误的"不可引用"判决。

**根因（源码级，可核验）**：DejaGnu 写汇总块时，对每一类计数**只在值大于 0 时才输出该行**。
`/usr/share/dejagnu/framework.exp`（Debian/Ubuntu `dejagnu` 包，`runtest --version` 报
`DejaGnu version 1.6.2`；同文件 `:22 set frame_version	1.6.2`），`proc log_summary` 起于 `:391`，
输出循环在 `:448–464`：

```tcl
448    foreach x { PASS FAIL XPASS XFAIL KPASS KFAIL UNRESOLVED UNTESTED UNSUPPORTED } {
449        set val $test_counts($x,$which)
450        if { $val > 0 } {                       # ← 零计数 = 整行不输出
451            set mess "# of $test_counts($x,name)"
...
462            clone_output "$mess\t$val"
463        }
464    }
```
`:1000 set test_counts(FAIL,name) "unexpected failures"` 给出名字映射，`if { $val > 0 }`
就是"零则省略"的**直接成因**：`FAIL` 计数为 0 ⇒ 字符串 `# of unexpected failures` 根本不会被写出。

**等价实测（不需要读 Tcl 也能验证，同机、同一份 runtest）**：取四份 `.sum`，比较
"`XPASS` 条数"与"是否存在 `# of unexpected successes` 行"：

| `.sum` | `grep -c '^XPASS'` | `grep -c '^# of unexpected successes'` |
|---|---|---|
| 14.4.0 `libstdc++.sum` | **0** | **0** |
| 15.3.0 `libstdc++.sum` | **0** | **0** |
| 14.4.0 `gcc/gcc.sum` | **17** | **1** |
| 15.3.0 `gcc/gcc.sum` | **17** | **1** |

同一台机器、同一个 `runtest`、同一版本号：**XPASS=0 的两份都没有那行，XPASS=17 的两份都有**；
而 15.3.0 的 `libstdc++.sum` 同时**有** `# of unexpected failures 4`（因为它 FAIL≠0）却
**没有** `# of unexpected successes`（因为它 XPASS=0）——**同一份文件里，行跟着计数走**。
这条比源码引用更不容易被绕过：它直接证明"行是否存在"由计数决定，而不是由"是否跑完"决定。

**纠正后的收口判据**（本文件此后一律采用）：

| 判据 | 是否必需 | 说明 |
|---|---|---|
| `.log` 末行为 `runtest completed at …` | **必需** | 最强的单条判据：它只在整个 runtest 正常退出时写出 |
| `=== <tool> Summary ===` 块两侧齐全（`.sum` 与 `.log`） | **必需** | 头行 + 其后计数行 |
| `grep -c '^Test run by'` = 1 且无分片目录／`*.sum.sep` | 必需（本机 `-jN` 场景） | 排除"分片半成品"这一类假收口 |
| `.sum` 的 mtime 连续两次 `stat` 不变 | 必需（本机 `-jN` 场景） | §3.1 的坑 |
| 链 driver 的 `rc=0` 收尾行 | 参考 | 见 `wrk/chain.log` |
| ~~`.sum` 含 `# of unexpected failures`~~ | **不可用** | 零失败时按定义不出现（本节）；**它对 `gcc.sum`/`g++.sum` 仍偶然成立，纯粹因为那两个套件的 FAIL≠0** |

**遗留（本 run 不修，属另一处改动面）**：`wrk/gcc14-check.sh:28` 与
`tools/sum-fail-triage.sh:38–45` 的判据仍是有缺陷的那一版；它们对零失败套件会误判。
把 `grep -q '# of unexpected failures'` 换成"`runtest completed at` + Summary 块 + 单次
`Test run by` + mtime 两次 stat 不变"这一组条件，是独立于本文件的代码改动 ——
已入队为 `01a257a0-cfe3-7852-b7b8-7555693f6709`（tag `bug`，repo `/home/nick/work/cxx-hunt`，
payload 内含上面这份源码引用与两条回归用例），**不在本文件的一次提交里改**。

### 6.8 §六 的复算脚本

```bash
b14=/mnt/sda1/gccdev/gccs-build/14.4.0/x86_64-pc-linux-gnu/libstdc++-v3/testsuite
b15=/mnt/sda1/gccdev/gccs-build/15.3.0/x86_64-pc-linux-gnu/libstdc++-v3/testsuite

grep -n 'runtest completed at' $b14/libstdc++.log            # 107256，且是最后一行
grep -n '=== libstdc++ Summary ===' $b14/libstdc++.sum $b14/libstdc++.log   # 20089 / 107251
grep -n '^# of' $b14/libstdc++.sum                           # 20091–20093，三行
grep '^# of' $b14/libstdc++.sum
grep -c '^PASS' $b14/libstdc++.sum                           # 19562
grep -c '^XFAIL' $b14/libstdc++.sum                          # 127
grep -c '^UNSUPPORTED' $b14/libstdc++.sum                    # 385
grep -cE '^(PASS|FAIL|XFAIL|XPASS|UNRESOLVED|UNSUPPORTED|UNTESTED|KFAIL):' $b14/libstdc++.sum  # 20074
grep -c '^FAIL' $b14/libstdc++.sum                           # 0
grep -n '^FAIL' $b14/libstdc++.sum ; echo "exit=$?"          # 无输出，exit=1
grep -c '^UNRESOLVED' $b14/libstdc++.sum                     # 0
grep -c 'WARNING: program timed out' $b14/libstdc++.log      # 0
grep -ci 'fail' $b14/libstdc++.sum                           # 182 ← 陷阱：127 XFAIL + 54 名字含 fail 的 PASS + 1 汇总行
grep -c '^Test run by' $b14/libstdc++.sum $b14/libstdc++.log  # 1 / 1

# 15.3.0 基准
grep -n '^# of' $b15/libstdc++.sum                           # 20697–20701，五行
grep -n '^FAIL\|^UNRESOLVED' $b15/libstdc++.sum
grep -n 'WARNING: program timed out' $b15/libstdc++.log      # 23349 / 53578 / 83299 / 96803

# 零计数行省略：源码 + 等价实测
grep -n 'proc log_summary' /usr/share/dejagnu/framework.exp  # 391
sed -n '448,464p' /usr/share/dejagnu/framework.exp           # foreach … if { $val > 0 } … clone_output
runtest --version | head -1                                  # DejaGnu version 1.6.2
for f in $b14/libstdc++.sum $b15/libstdc++.sum \
         /mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/gcc/gcc.sum \
         /mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite/gcc/gcc.sum; do
  printf '%s XPASS=%s has-line=%s\n' "$f" \
    "$(grep -c '^XPASS' $f)" "$(grep -c '^# of unexpected successes' $f)"; done
#   → 两份 libstdc++.sum: 0/0 ；两份 gcc.sum: 17/1

# 链收尾
cat /home/nick/.gopi/sessions/01a251c5-702c-79f0-a3c7-abf211422f25/wrk/chain.log
```
本 run 把这些命令整块跑过一遍，完整原始输出另存为
`/home/nick/.gopi/sessions/01a25620-ff2b-7cac-84bb-77dbe65063d9/s6-libstdcxx-recompute.out`
（脚本 `s6-libstdcxx-recompute.sh` 同目录；证据目录在 git 之外，不进本仓工作树）。

### 6.9 第 2 套件 `check-gcc-c++`（`g++`）逐 FAIL 归类（本 run 交付）

**本节由本 run（任务 `01a2564c-115e-7132-8fd6-f223185d60a1`）新增**，是 §六 开头那句
「第 2 套件由并行行 `01a25620-e49c` 负责」的实际交付物 —— 该行的分支在 git 里从未出现过
（`git branch -a --list '*01a25620*'` 无输出），`g++` 的逐条归类此前一直是空的。
本节只填充 g++ 子节，**不改动 §一~§五 与 §6.1~§6.8 的任何一行**。

`S14=/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/g++/g++.sum`
`L14=/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/g++/g++.log`
`S15=/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite/g++/g++.sum`
`L15=/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite/g++/g++.log`

#### 6.9.1 触发判据逐条命中（briefing 的三条 + §6.7 纠正后的四条）

briefing 给的三个触发条件，全部实测命中：

| # | 触发判据 | 实测输出 | 结论 |
|---|---|---|---|
| a | `wrk/gpp.meta` 存在 | `suite=gpp rc=0 secs=4297 sum=…/g++/g++.sum sum_bytes=21891539 summary_line=1` | ✓ |
| b | `summary_line=1` | 上行的 `summary_line=1` | ✓（语义是「FAIL 计数非零」，不是「跑完没有」，见 §6.7） |
| c | `.sum` 含 `# of unexpected failures` | `g++/g++.sum:273538:# of unexpected failures	1` | ✓ |

> **取证口径**：`wrk/` 目录（`gpp.meta`、`chain.log`）位于证据目录
> `/home/nick/.gopi/sessions/01a251c5-702c-79f0-a3c7-abf211422f25/wrk/`，
> **不**在构建树里（`ls /mnt/sda1/gccdev/gccs-build/14.4.0/wrk` → `No such file or directory`）。
> 本 run 第一次按字面去构建树里找 `wrk/gpp.meta` 落空，是路径口径问题，不是文件不存在。

再按 §6.7 纠正后的四条收口判据复核（工具 `tools/sum-fail-triage.sh` 的 `is_closed()` 自带）：

```
C1 .log 末行               runtest completed at Wed Dec  9 00:31:04 2026
C2a .sum Summary 头        273535:		=== g++ Summary ===
C2b .log Summary 头        763192:		=== g++ Summary ===
C2c .sum ^# of 行数        4
C3  ^Test run by（.sum/.log） 1 / 1
C3  比 .sum 新的 *.sum.sep   0            ← 合并已发生
    （残存 g++/g++.sum.sep mtime 00:30:40.21，**早于** .sum 的 00:31:06.43，是合并后残留，不是未收口；见 §6.7）
C4  .sum mtime 两次 stat      1796747466 21891539 / 1796747466 21891539（相隔 12 秒不变）
```

**工具判决**：`### closed=1（C1 runtest completed / C2 Summary+ # of / C3 单次全量且无更新分片 / C4 mtime 静置）`，
退出码 **0**（**未**传 `ALLOW_PARTIAL`）。→ 行号**可引用**。

> **与 §五 第 2 项的关系**：§五 那一行写「触发条件未到（`grep -c '^# of'` = 0，PASS 1825）」，
> 那是 `2026-12-08 23:27:29` 的实况（§四 也是那个时刻的过程记录）。**§五 与 §四 保留原样不动**；
> 本节就是那一行的触发条件达成后的执行结果 —— 现在 `grep -c '^# of'` = **4**、PASS = **259420**。

#### 6.9.2 官方计数行 vs 正文复算（读者可逐条重算）

```
$ grep -n '^# of' $S14
273537:# of expected passes		259420
273538:# of unexpected failures	1
273539:# of expected failures		2801
273540:# of unsupported tests		11244
```

| 判定 | `grep -c '^<TAG>:'`（14.4.0） | 官方计数行 | 15.3.0 同项 |
|---|---|---|---|
| `PASS` | **259420** | `# of expected passes 259420` ✓ | **243589** |
| `FAIL` | **1** | `# of unexpected failures 1` ✓ | **1** |
| `XPASS` | **0** | 无此行（零计数省略，§6.7） | **0** |
| `XFAIL` | **2801** | `# of expected failures 2801` ✓ | **2283** |
| `UNRESOLVED` | **0** | 无此行 | **0** |
| `UNSUPPORTED` | **11244** | `# of unsupported tests 11244` ✓ | **1541** |
| `KPASS`/`KFAIL`/`UNTESTED` | 0 / 0 / 0 | 无对应行 | 0 / 0 / 0 |

**总数闭合（两版都闭合）**：

```
14.4.0: 259420 + 1 + 2801 + 11244 = 273466
        == grep -cE '^(PASS|FAIL|XFAIL|XPASS|UNRESOLVED|UNSUPPORTED|UNTESTED|KFAIL):' $S14 = 273466
        .sum 总行数 273542 = 273466 判定行 + 76 头部/分段/汇总行
15.3.0: 243589 + 1 + 2283 + 1541 = 247414
        == 同一 grep 复算 $S15 = 247414
```

**两个数字必须先说清，否则会误读成「14.4.0 比 15.3.0 好」**：

1. **PASS 差 15831 ≠ 质量差、也不是回归**。两棵源码树的 `g++.dg` 用例集合不同：
   实测 `.C` 文件 **17074（14.4.0）vs 18031（15.3.0）**、`.cc` **172 vs 182**、`.exp` **33 vs 33**。
   按 `.exp` 分段统计（`Running … .exp` 切段、段内数 `^PASS:`）：两版**各有 30 个有 PASS 的段**，
   **名字完全相同**，其中 **23 段的 PASS 数不同、7 段逐字相同**
   （`bprob.exp` 56 / `compat.exp` 210 / `guality.exp` 260 / `simulate-thread.exp` 76 /
   `stackalign.exp` 296 / `struct-layout-1.exp` 295 / `tree-prof.exp` 78）。
   23 段的差值**精确加总 = 15831**（即 PASS 总差），逐段点名：

   | 14.4.0 多出的 PASS | 段 | 14.4.0 少出的 PASS | 段 |
   |---|---|---|---|
   | +6670 | `old-deja.exp`（26744 vs 20074） | −2396 | `modules.exp`（8426 vs 10822） |
   | +3547 | `dg.exp`（151892 vs 148345） | −307 | `dg-torture.exp`（10102 vs 10409） |
   | +2875 | `analyzer.exp`（12171 vs 9296） | −200 | `coro-torture.exp`（1731 vs 1931） |
   | +2623 | `gomp.exp`（24207 vs 21584） | −62 | `coroutines.exp`（527 vs 589） |
   | +1607 | `goacc.exp`（9802 vs 8195） | −54 | `pch.exp`（324 vs 378） |
   | +649 | `dwarf2.exp`（3362 vs 2713） | −27 | `debug.exp`（933 vs 960） |
   | +205 / +194 / +159 | `dfp.exp` / `tm.exp` / `gcov.exp` | −12 | `lto.exp`（1705 vs 1717） |
   | +123 / +88 / +68 / +45 / +27 / +12 | `vect` / `i386` / `goacc-gomp` / `tls` / `charset` / `ecos` | −3 | `plugin.exp`（417 vs 420） |

   两侧差额：`+18892 − 3061 = 15831` ✓（与 `259420 − 243589` 逐字相等；
   `18892` = 上表 14.4.0 多出的 15 项之和，`3061` = 少出的 8 项之和）——**这条闭合是本节的硬验证**：
   分段统计不是"看着像"，它把 PASS 总差一分不剩地分解到 23 个 `.exp` 上。
   `.sum` 的 `Running … .exp` 行是 **58 vs 60** 且**有名字差异**：15.3.0 多
   `g++.target/gcn/gcn.exp`、`g++.target/m68k/m68k.exp`、`g++.target/pru/pru.exp`，
   14.4.0 多 `g++.target/nios2/nios2.exp`（这四个都是**空段**：`Running` 了但一条 PASS 都没有，
   交叉目标不适用于本机 `x86_64-pc-linux-gnu`）。所以「58 vs 60」只差在目标架构段，
   **有判定行的 30 个段名字完全相同**。
   **诚实边界**：差 15831 的**逐条归因本 run 不做**（那是 17074 vs 18031 个用例逐个比对的工作量），
   这里只声明「测试源集不同，`# of expected passes` 不可跨版相减」。这与 §6.5 对
   `libstdc++` 给出的同一结论一致。
2. **`XFAIL` 2801 vs 2283** 同理（期望失败条数随用例集变动），不构成回归判据。

#### 6.9.3 逐条归类表（14.4.0 `g++`，口径 = 「每一条 FAIL」）

`tools/sum-fail-triage.sh $S14 $L14 g++-14.4.0` 的原文输出：

```text
## 2. 逐条归类
CATEGORY	SUM-LINE	LOG-LINE	TESTNAME	EVIDENCE
guality-optimized-out	220722	603968	FAIL: g++.dg/guality/pr55665.C   -O2 -flto -fno-use-linker-plugin -flto-partition=none  line 23 p == 40	<optimized out> != 40

## 3. 类别合计
     1  guality-optimized-out

真实语义回归（可疑：既非 XPASS、也非 GDB/编排器证据类）= 0（其中 excess-errors-diag 0 / no-evidence 0）
```

| # | 用例（TESTNAME 逐字） | 类别 | `SUM-LINE` | `LOG-LINE` | 证据原文（≤150 字，逐字） |
|---|---|---|---|---|---|
| 1 | `FAIL: g++.dg/guality/pr55665.C   -O2 -flto -fno-use-linker-plugin -flto-partition=none  line 23 p == 40` | `guality-optimized-out` | **220722** | **603968** | `<optimized out> != 40` |

**行号回读自校验（逐字相等）**：

```
$ sed -n '220722p' $S14
FAIL: g++.dg/guality/pr55665.C   -O2 -flto -fno-use-linker-plugin -flto-partition=none  line 23 p == 40
$ sed -n '603969p' $L14
FAIL: g++.dg/guality/pr55665.C   -O2 -flto -fno-use-linker-plugin -flto-partition=none  line 23 p == 40
$ diff <(sed -n '220722p' $S14) <(sed -n '603969p' $L14)
(无输出 → IDENTICAL)
$ sed -n '603968p' $L14            # 工具选的证据行（marker）
<optimized out> != 40
```

即：`SUM-LINE 220722` 的判定行，在 `LOG-LINE 603969` 处**逐字重现**；证据行 `603968` 是它的**上一行**。
工具把 `LOG-LINE` 指向 marker 行（`603968`）而不是判定行本身（`603969`），两者都已列出，不混用。

**`.log` 原始上下文（`603960–603969`，10 行，逐字，未截断）**：

```
Spawning: gdb -nx -nw -quiet -batch -x pr55665.gdb ./pr55665.exe
spawn gdb -nx -nw -quiet -batch -x pr55665.gdb ./pr55665.exe
Breakpoint 1 at 0x4011af: file /mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc/testsuite/g++.dg/guality/pr55665.C, line 23.

Breakpoint 1, A::A (this=<optimized out>, x=<optimized out>, this=<optimized out>, x=<optimized out>) at …/g++.dg/guality/pr55665.C:23
23	  foo (p);		// { dg-final { gdb-test 23 "p" "40" } }
$1 = <optimized out>
$2 = 40
<optimized out> != 40
FAIL: g++.dg/guality/pr55665.C   -O2 -flto -fno-use-linker-plugin -flto-partition=none  line 23 p == 40
```

**这条为什么不是语义回归（三重证据，全部可复算）**：

1. **判定点是 gdb 读变量，不是编译器诊断**。用例源码 `g++.dg/guality/pr55665.C:23`
   是 `{ dg-final { gdb-test 23 "p" "40" } }`；`.log` 里 gdb 输出 `$1 = <optimized out>` / `$2 = 40`，
   随后 `<optimized out> != 40`。这正落进 §一 表格的 `guality-optimized-out` 行。
2. **同一用例的编译与执行全 PASS**。`$S14` 里该用例 8 个编译档共 24 条判定：

   | 编译档 | `.sum` 行 | 结果 |
   |---|---|---|
   | `-O0` | 220711–220713 | 3 PASS |
   | `-O1` | 220714–220716 | 3 PASS |
   | `-O2` | 220717–220719 | 3 PASS |
   | **`-O2 -flto -fno-use-linker-plugin -flto-partition=none`** | 220720 / 220721 / **220722** | excess errors **PASS** / execution **PASS** / 变量读 **FAIL** |
   | `-O2 -flto -fuse-linker-plugin -fno-fat-lto-objects` | 220723–220725 | PASS / PASS / **UNSUPPORTED** |
   | `-O3 -g` | 220726–220728 | 3 PASS |
   | `-Os` | 220729–220731 | 3 PASS |
   | `-Og` | 220732–220734 | 3 PASS |

   失败档的 `(test for excess errors)` 与 `execution test` **都是 PASS** —— 编译成功、程序运行
   且 `abort()` 未触发（`main` 检查 `a.a != 41`）。只有「gdb 在 `-O2` 的 LTO 剖分下读到 `p`」这一条失败。
3. **同机 15.3.0 上是同一条、同一档、同样输出** —— 即**不是 14.4.0 独有**：

```
$ grep -n '^FAIL' $S15
199199:FAIL: g++.dg/guality/pr55665.C   -O2 -flto -fno-use-linker-plugin -flto-partition=none  line 23 p == 40
$ grep -n '^FAIL: g++.dg/guality/pr55665.C' $L15
572330:FAIL: …（逐字同上）
$ sed -n '572327,572330p' $L15
$1 = <optimized out>
$2 = 40
<optimized out> != 40
FAIL: g++.dg/guality/pr55665.C   -O2 -flto -fno-use-linker-plugin -flto-partition=none  line 23 p == 40
```

**15.3.0 的基准（briefing 给的四个数全部实测对上）**：

```
$ grep -n '^# of' $S15
247487:# of expected passes		243589
247488:# of unexpected failures	1
247489:# of expected failures		2283
247490:# of unsupported tests		1541
```

243589 PASS / 1 FAIL / 2283 XFAIL / 1541 UNSUPPORTED —— 与 briefing 逐字一致，
且 15.3.0 的唯一 FAIL **就是** `guality pr55665.C`（`$S15:199199`）**同一个编译档**。
15.3.0 `.log` 末行 `runtest completed at Mon Dec  7 21:55:02 2026`，`grep -c 'WARNING: program timed out'` = **0**
（两版 timeout 都是 0，所以本套件**没有需要串行单跑取证的条目**）。

#### 6.9.4 判读与边界（不许外推的部分）

- **`g++` 套件与 15.3.0 的 FAIL 集合完全相同**：都是 `{guality/pr55665.C -O2 -flto -no-use-linker-plugin}`，
  同一条 `p == 40` 的 gdb 读取失败，同一条 `.log` 输出 `<optimized out> != 40`。
  所以「14.4.0 相对 15.3.0 多/少什么」在这个套件上是**空集**——不是「14.4.0 更干净」。
- **`guality` 类在本文件的口径里一律不计入真实语义回归**（§一 表格）。若有人要把 gdb
  调试信息质量当缺陷，那是独立的调试信息条目，需要另行取证（例如对比两版 `-O2 -flto`
  下的 DWARF），**不在本节范围内**，本 run 也没有做。
- **没有做的一件事并如实标注**：本 run **没有**单独 `runtest --tool g++ guality.exp` 重跑
  `pr55665.C` 做二次确认。理由是 §一 要求的「串行单跑取证」触发条件是「`Excess errors` 为空 +
  只有 `exit status is 1`」这类**可疑**条目；本条 `Excess errors` 是 PASS、有明确的 `<optimized out>`
  marker、且 15.3.0 上有逐字相同的对照 —— 三条证据都在 `.log` 里，不需要重跑。重跑还会与
  已完成链的结果产生第二套行号，反而引入不可比。

#### 6.9.5 结论句

> **`check-gcc-c++`（GCC 14.4.0）真实语义回归 = 0。**

依据（全部为上面已贴出的实测，无外推）：官方 `# of unexpected failures` **1** ==
`grep -c '^FAIL' $S14` **1** == 归类表**1** 行；这 1 条归类为 `guality-optimized-out`
（`$S14:220722` / 证据 `$L14:603968` 逐字 `<optimized out> != 40`），既非 `excess-errors-diag`
也非 `no-evidence`；`grep -c 'WARNING: program timed out' $L14` = **0**；
`grep -c '^UNRESOLVED'` = **0**；`grep -c '^XPASS'` = **0**；
`runtest completed at` 在 `$L14` 最后一行（`763227:runtest completed at Wed Dec  9 00:31:04 2026`）。
同一条 FAIL 在 15.3.0 上**逐字相同**（`$S15:199199` / `$L15:572330`），故它不构成两版之间的差异。

#### 6.9.6 本节的复算脚本

整块可复跑（只读，不写任何被引用文件）：

```bash
B14=/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/g++
B15=/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite/g++
W=/home/nick/.gopi/sessions/01a251c5-702c-79f0-a3c7-abf211422f25/wrk
S14=$B14/g++.sum; L14=$B14/g++.log; S15=$B15/g++.sum; L15=$B15/g++.log

# 触发判据（注意：wrk/ 在证据目录，不在构建树）
cat $W/gpp.meta                        # summary_line=1
cat $W/chain.log                       # suite=gpp rc=0 … summary_line=1 / done 2026-12-09T04:32:22+08:00
grep -n '# of unexpected failures' $S14      # 273538
systemctl --user is-active gopi-gcc14-check  # inactive
date -Is                                     # 采集时刻

# 收口（§6.7 四条）
tail -1 $L14                                       # runtest completed at …00:31:04 2026
grep -n '=== g++ Summary ===' $S14 $L14            # 273535 / 763192
grep -c '^# of' $S14                               # 4
grep -c '^Test run by' $S14 $L14                   # 1 / 1
find $B14 -maxdepth 1 -name '*.sum.sep' -newer $S14 | wc -l   # 0（比 .sum 新的分片为 0）
stat -c '%Y %s' $S14; sleep 12; stat -c '%Y %s' $S14          # 两次相同

# 计数闭合
grep -n '^# of' $S14
for t in PASS FAIL XPASS XFAIL KPASS KFAIL UNRESOLVED UNTESTED UNSUPPORTED; do
  printf '%-12s %s\n' "^$t:" "$(grep -c "^$t:" $S14)"; done
grep -cE '^(PASS|FAIL|XFAIL|XPASS|UNRESOLVED|UNSUPPORTED|UNTESTED|KFAIL):' $S14  # 273466
wc -l < $S14                                                                     # 273542
grep -c 'WARNING: program timed out' $L14                                        # 0

# 唯一 FAIL 的逐字回读
sed -n '220722p' $S14
sed -n '603969p' $L14
diff <(sed -n '220722p' $S14) <(sed -n '603969p' $L14)   # 无输出
sed -n '603960,603969p' $L14                             # 10 行上下文

# 工具（不传 ALLOW_PARTIAL）
tools/sum-fail-triage.sh $S14 $L14 g++-14.4.0           # closed=1，exit 0

# 同一用例的其他编译档
grep -n 'pr55665\.C' $S14        # 220711–220734，仅 220722 是 FAIL

# 15.3.0 基准
grep -n '^# of' $S15             # 247487–247490：243589 / 1 / 2283 / 1541
grep -n '^FAIL' $S15             # 199199，同一条
grep -n '^FAIL: g++.dg/guality/pr55665.C' $L15   # 572330
tail -1 $L15                     # runtest completed at Mon Dec  7 21:55:02 2026

# 用例集差异（说明 PASS 不可跨版相减）
for d in /mnt/sda1/gccdev/gccs/gcc-{14.4.0,15.3.0}/gcc/testsuite/g++.dg; do
  printf '%s .C=%s .cc=%s .exp=%s\n' "$d" \
    "$(find $d -name '*.C' | wc -l)" "$(find $d -name '*.cc' | wc -l)" "$(find $d -name '*.exp' | wc -l)"; done
diff <(grep '^Running .*\.exp' $S14 | sed 's#.*/gcc-14.4.0/##' | sort) \
     <(grep '^Running .*\.exp' $S15 | sed 's#.*/gcc-15.3.0/##' | sort)
```

本 run 把上面整块跑过一遍，完整原始输出（166 行）另存为
`/home/nick/.gopi/sessions/01a2564c-115e-7132-8fd6-f223185d60a1/s69-gpp-recompute.out`
（脚本 `s69-gpp-recompute.sh` 同目录；证据目录在 git 之外，不进本仓工作树）。
