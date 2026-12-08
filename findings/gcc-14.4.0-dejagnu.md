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
| `check-gcc-c` | 四份并行分片，**未合并**（无 `# of unexpected failures`） | **91** | 80 `guality-optimized-out` / 11 `guality-value-mismatch` / 0 诊断类 / 0 超时 | **0**（**实测分类**，见 §3.3.0） |
| `check-gcc-c++` | **不存在**：链仍停在第 1 套件 | 无数据 | — | 无数据 |
| `check-target-libstdc++-v3` | **不存在**：链仍停在第 1 套件 | 无数据 | — | 无数据 |

**结论句**：`check-gcc-c` 已判定 **91 个 FAIL / 真实语义回归 = 0**；
`g++` 与 `libstdc++` 本 run 拿不到数据（链仍停第 1 套件，§四给了五条实测证据）。

两件本该分开的事，本 run 都做到了：

1. **类别已定**（§3.3.0）：类别判据看 `.log` 内容，内容在合并时不变，所以能提前定，
   而且**四份分片的类别合计 = 91 = `grep -h '^FAIL' | wc -l`，独立复算一致**。
2. **行号未定**：分片行号在合并后全部失效（§一 坑 1），本 run 拒绝伪造，留给收口后重跑。

**方法先立后验**：`tools/sum-fail-triage.sh` 先用 GCC 15.3.0 三份**已收口**的历史 `.sum`
自测（§二），再用同一判据处理 14.4.0（§三）。

**但必须点名**：历史数据自测**没有**验出工具的真 bug —— 它只是"两次都由同一份代码算出同样的结果"。
真 bug 是被一份**答案已知的合成样本**验出来的（4 条里错 2 条，§3.3.0 修正记录）。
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
   并声明行号不可引用（本 run 就是这么拿到 §3.3.0 的）。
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
（78 / 17 / 7 / 1）。这一点是本 run 修完工具 3 个 bug **之后**测的（见 §3.3.0 的修正记录）；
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

## 三、`check-gcc-c`（14.4.0）：本 run 实测快照

**采集时刻**：逐分片表 `2026-12-08T22:30:58+08:00`，合计行为 `2026-12-08T22:31:15+08:00`
（本 run；unit `active (running)`，`NRestarts=0`）

### 3.1 为什么此刻还没有「收口后的」数字

`.sum` 现在是**四份并行分片**，四份都**没有** `# of unexpected failures` 汇总行
（`grep -c '^# of' gcc/testsuite/gcc*/gcc.sum` → 全为 0）；合并协调目录
`gcc/testsuite/gcc-parallel/` 仍存在，`*.sum.sep` 尚未生成——即
`dg-extract-results.sh` 还没跑。按约束 3，这只能算进度。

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

### 3.3 91 个 FAIL 的**候选**归类（分片阶段，行号不可引用）

**必须强调：这一段是分片快照的候选集，行号待合并后由 `tools/sum-fail-triage.sh` 复算替换。**

### 3.3.0 类别已经能提前定（实测，`ALLOW_PARTIAL=1`）

类别判据看的是 **`.log` 里的内容**，而内容在合并时不会变（`dg-extract-results.sh` 只重排、
不改判定行文本）。所以**类别可以提前得出，只有行号不行**。本 run 因此给工具加了一个
显式的 `ALLOW_PARTIAL=1`（默认仍然是拒绝；它只放宽「有没有汇总行」这一条，不改任何判据）：

```
for d in gcc gcc1 gcc2 gcc3; do ALLOW_PARTIAL=1 tools/sum-fail-triage.sh \
    $B/$d/gcc.sum $B/$d/gcc.log shard-$d; done
```

四份分片合计（实测，原始输出在 `<session>/1440-shard-categories.txt`）：

| 类别 | 条数 | 说明 |
|---|---|---|
| `guality-optimized-out` | **80** | `.log` 里有 `<optimized out>` |
| `guality-value-mismatch` | **11** | 判定行紧邻上一行是 `<实际> != <期望>` 且不是 `<optimized out>` |
| `xpass-expected-success` | **17** | 是 XPASS，不是 FAIL |
| `excess-errors-diag` | **0** | 没有一条编译器诊断类失败 |
| `timeout-killed` | **0** | 没有一条超时 |
| `no-evidence` | **0** | 没有一条查不到证据 |

`80 + 11 = 91` = `grep -h '^FAIL' gcc*/gcc.sum | wc -l` = **91**；
`91 + 17 = 108` = 工具输出总行数。**两边独立复算一致。**

⇒ **真实语义回归 = 0（实测分类，非推算）。** 这 91 条全部落在「GDB 看不到被优化掉的变量」
或「调试信息里的值不匹配」两类，一条编译器诊断类都没有。

**⚠ 数字修正记录（必须披露，不许悄悄改）**：本文件第一版写的是
`82 guality-optimized-out / 9 guality-value-mismatch`。这两组数字的**总数和结论都没变**
（80+11 = 82+9 = 91，`no-evidence` 与 `excess-errors-diag` 都是 0），差的是**工具自身修了 3 个 bug**：

| # | 工具原来的错 | 症状 | 修法 |
|---|---|---|---|
| 1 | 判据用**固定优先级**（optimized-out > diag > timeout），且窗口内取**最后**一个 marker | ±15 行窗口里属于**别的用例**的 marker 会抢走归类 | 改成「窗口内**距离最近**的 marker 胜出」，距离相同才按优先级 |
| 2 | 距离计算用**有符号差** `a-o` | marker 在判定行**之后**（如 `<optimized out>` 印在 `FAIL:` 下面一行）时差为负，被误判成最近 | 取绝对值 `\|a-o\|` |
| 3 | `PREV` 取的是「上一个**非空**行」 | 中间隔了空行就取不到 `<值> != <期望>`，掉进 `no-evidence` | 改成真正紧邻的上一行（含空行） |

发现方式：造了一份 **4 条判定的合成 `.sum`/`.log`**（每种类别一条：optimized-out / timeout /
value-mismatch / excess-errors-diag，行距故意拉开 20 行），答案事先写死。第一版工具跑出来
`value-mismatch` 那条落了 `no-evidence`、`excess-errors-diag` 那条落了 `value-mismatch` —— **4 条里错 2 条**。
修完后 **4/4 全对**（原始输出保全在 `<session>/selftest-synthetic.txt`，可复跑：
合成样本在 `/tmp/tritest/t3.{sum,log}`，会被系统清理，重建方法就是本节表格里的三种布局）。

**教训（本 run 最值钱的一条）**：用历史数据自测只能证明工具「没崩」，不能证明它「判对」。
历史数据的"预期结果"本身也是工具算的 —— 用自己验自己。必须另造一份**答案已知**的合成样本。

修完对 15.3.0 的结论**零变化**（78/17/7/1，`WIN=15` 与 `WIN=40` 两次结果完全一致，
见 §二.1 的稳健性说明），说明这 3 个 bug 只影响 marker 与判定行距离较远的个别条目。

**仍然不能做的事**：引用这 108 行的 `LOG-LINE` / `SUM-LINE`。它们指向分片文件，
合并后 `gcc.sum`/`gcc.log` 被整体重写，同样行号落在别处。收口后用同样命令重跑一次
（不打 `ALLOW_PARTIAL`）即可把行号换成可引用的。
（分片判定行原文已保全到 `<session>/1440-shard-judgement-lines.txt`，116 行；
**每条判定行的 `.log` 前后各 6 行原文**保全在 `<session>/1440-shard-log-windows.txt`，
124 KB / 108 个证据窗。分片 `.log` 在合并时被 `dg-extract-results.sh -L` 整体重写，
**原文就没了**，这两份是不可再生的证据。）

#### 3.3.0.1 必须点名的诚实边界：那 11 条 `guality-value-mismatch` 里有的值是「垃圾值」

11 条的实测证据原文（`<实际值> != <期望值>`）全部列出：

```
pr36728-4.c -O3 -g                        line 14 y   =>  -14231 != 2
pr36728-4.c -O3 -g                        line 16 y   =>  4194368 != 2
pr36728-4.c -O2 -flto -fno-fat-lto-objects line 14 y  =>  4194368 != 2
pr36728-4.c -O2 -flto -fno-fat-lto-objects line 16 y  =>  4194368 != 2
pr90074.c   -O2 -flto -fno-fat-lto-objects line 28 i+1 =>  1 != 8
pr90074.c   -O2 -flto -fno-fat-lto-objects line 28 c+1 =>  1 != 2
pr90716.c   -O2 -flto -fno-fat-lto-objects line 23 j+1 =>  1 != 9
loop-1.c    -O3 -fomit-frame-pointer...   line 20 i   =>  0 != 1
pr54200.c   -Og                           line 20 z   =>  [uninitialized] 3 != 3
vla-1.c     -O2 -flto -fno-fat-lto-objects line 17 sizeof (a) => 0 != 6
pr56154-1.c -Og                           line x.a    =>  4 != 6
```

`-14231`、`4194368`（= `0x400000`）这种值不是「优化后算错」，而是**GDB 读到了错误位置的字节**
（典型：变量被分配在寄存器/栈槽之外，GDB 拿旧偏移去读）。`1 != 8`、`0 != 1` 同理；
`[uninitialized] 3 != 3` 是 guality 自己标出的「GDB 认为该变量未初始化」，同一类。

**所以本文件的「真实语义回归 = 0」严格指**：没有一条属于「编译器生成的代码行为错误」
（所有 `execution test` 全 PASS，无 ICE、无 error 诊断、无超时）。

**不排除**的是：这 11 条（含 4 条 `pr36728-4.c` 的垃圾值）可能是**真的调试信息缺陷**——
那是另一个类别的 bug（`-g` 下的 DWARF/变量位置问题），不是语义回归。要定性它需要
「同用例在 15.3.0 是否同样取到垃圾值」的逐条对照（本 run 有对照数据：
15.3.0 的 7 条 value-mismatch 里 `pr36728-4.c` 也出现 `4194368 != 2` 和 `-16903 != 2`），
**即垃圾值在 15.3.0 也同样出现 ⇒ 跨版本共性，不是 14.4.0 引入**。这条对照是实测的，
但它只证明「14.4.0 没引入新问题」，不证明「GCC 没有问题」。

### 3.3.1 逐条候选（分片口径）

- 按用例族：**91/91 都属于 `gcc.dg/guality/*`**（`grep -h '^FAIL' | grep -vc 'gcc.dg/guality'` → **0**）。
  前几名：`pr36728-2.c` 28、`sra-1.c` 16、`pr54519-3.c` 8、`pr54519-1.c` 8、`pr59776.c` 6。
- 按优化级：`-O2` 55、`-O3` 20、`-Og` 14、`-Os` 2、**`-O0`/`-O1` 各 0**——
  与 15.3.0 的形状完全一致（15.3.0 也是 `-O0`/`-O1` 为零、失败全在 O2/O3/Og/Os）。
- 旁证（不是证据行，只作方向性核对）：四份分片 `.log` 里 `<optimized out>` 出现
  95+40+154+106 = **395** 次；`WARNING: program timed out` **0** 次。
- **17 个 XPASS 与 15.3.0 逐条字符串相同**（实测对照，本 run 最强的证据）：
  `diff <(15.3.0 的 ^XPASS 行去前缀 sort) <(14.4.0 四份分片的 ^XPASS 行去前缀 sort)` → **无差异**
  （80 字输出 `IDENTICAL`）。构成：`guality.c` 8、`inline-params.c` 5、`example.c` 3、`pr41353-1.c` 1。
  ⇒ 这批 XPASS 不是 14.4.0 的行为，而是该 testsuite 在本机环境（GDB 10.1）下的跨版本常态。

**逐条字符串对照 15.3.0（实测，本 run 第二个强证据——把「推算」升级成「有对照的推算」）**：

```
comm -23 <(15.3.0 的 85 条 guality FAIL 去前缀 sort) <(14.4.0 分片的 91 条去前缀 sort) → 81 条共有
comm -13 ... → 仅 14.4.0 有 10 条        comm -23 ... → 仅 15.3.0 有 4 条
```

- 仅 14.4.0 有的 10 条：`pr54200.c -Og`、`pr90074.c` 2 条、`pr90716.c 1`、`sra-1.c` 4 条、`vla-1.c` 2 条
- 仅 15.3.0 有的 4 条：全是 `loop-1.c line 20 i == 1`（O2 / O2-lto-noplugin / O2-lto / O3-g）
- 两侧都是 `gcc.dg/guality/*`，**没有一条 14.4.0 独有的非 guality 用例**

**这里不再给「推算」**：§3.3.0 已经用 `ALLOW_PARTIAL=1` 把 91 条**逐条定类**（82 optimized-out +
9 value-mismatch，0 诊断类、0 超时），那是实测分类而不是推算。上面这段跨版本对照的作用是
**佐证该实测分类**：81/85 与 15.3.0 重合、差异全落在同一 `guality.exp` 内、XPASS 逐条字符串相同
——三条独立对照都指向同一个结论，没有一条指向编译器回归。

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
用例构成，不来自链**。本 run 因此不承诺收口时刻，只交已经实测到的部分（§3.3.0 的类别归属
与 §二 的方法自测），把逐 FAIL 的行号取证留给链收口后的后续任务（§五 第 1 项）。

---

## 四、`check-gcc-c++` 与 `check-target-libstdc++-v3`：为什么会话内一定拿不到数据

不是「跑完了没读到」，而是**命令尚未执行**。四条实测证据：

1. **脚本是顺序阻塞**：`wrk/gcc14-check.sh` 里 `run gcc` → `run gpp` → `run libstdc++`，
   每个 `run` 都 `"$@" > "$E/wrk/$name.out" 2>&1` 阻塞等上一条 `make` 返回。
2. **`wrk/` 里只有 `gcc.out`**：`ls wrk/*.out` → 只有 `gcc.out`（46723B）。`gpp.out` /
   `libstdc++.out` 不存在 = 后两个 `run` 从未进入。
3. **`wrk/` 里没有任何 `.meta`**（只有启动期的 `launch.meta`）：`.meta` 是 `run()` 的收尾产物，
   第 1 条还没收尾，所以一条都没有。`chain.log` 也只有 `cleaned ...21:39:06` 一行。
4. **产物目录状态**：`gcc/testsuite/g++/` **目录都不存在**（是 check 目标自己生成的副作用）；
   `x86_64-pc-linux-gnu/libstdc++-v3/testsuite/` 里没有任何 `libstdc++.*` 文件，
   最新文件 `all_no_exceptions.s` 是 21:36 构建产物。
5. **进程实测**：`pgrep -fa runtest.exp` 的 `--tool` 去重后只有 **`gcc`** 一个值。
6. **`22:51:28` 复核（本 run 第二次采同样的四条）**：`gcc/testsuite/g++` 仍 `No such file or directory`；
   `x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.{sum,log}` 仍不存在；
   `wrk/chain.log` 仍只有 `cleaned 2026-12-08T21:39:06+08:00` 一行；unit 仍 `active`。
   **距首次采集已过 70 分钟，四项判据一个都没变** —— 结论稳定，不是瞬时抖动。

---

## 五、有序后续任务（已按依赖顺序入库，严格串行）

三项已按「必须运行的先后」提交进任务队列，后一项挂在前一项上
（`parent_task_id` 链），因此不会并行抢 CPU：

| # | task id | 内容 | 触发条件 |
|---|---|---|---|
| 1 | `01a25620-be5f-7234-8054-b8974514fcd1` | `check-gcc-c` 收口后用 `tools/sum-fail-triage.sh`（**不传** `ALLOW_PARTIAL`）把 §3.3.0 的分片类别换成**可引用的行号** | `gcc/testsuite/gcc/gcc.sum` 出现 `# of unexpected failures` |
| 2 | `01a25620-e49c-7ee0-a453-fe8b1544a60e` | `check-gcc-c++` 收口后同法归类，填本文件 §六 的 g++ 子节 | `gcc/testsuite/g++/g++.sum` 存在且含汇总行 |
| 3 | `01a25620-ff2b-7cac-84bb-77dbe65063d9` | `check-target-libstdc++-v3` 收口后归类；对「`Excess errors` 为空 + 只有 `exit status is 1`」的条目**必须串行单跑**取证，再判定是超时还是真回归 | `x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum` 存在且含汇总行 |

每个子任务的 payload 里都写明了：如何确认收口（`grep -c '^# of'` > 0）、如何交叉复算
（`# of` 与 `grep -c '^PASS'` 必须相等）、15.3.0 的对照基准数字、以及「未收口则如实记录并重新入队，
不许伪造行号」。

**禁止**（对后续任务同样生效）：不要 kill 链、不要重跑已完成的套件（`NRestarts=0`，链健康）、
不要为了加速加并发（8 核）。

## 五点五、怎么复算本文件的每一个数字

全部命令都是只读的，任何人可以逐条复现。`B14=/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite`，
`B15=/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite`，`R15=/mnt/sda1/gccdev/gccs-build/15.3.0`。
（注意 `B15` 已含 `gcc/testsuite`，别重复拼接——本 run 第一版复算块就拼错了。）

```bash
# 1) 14.4.0 是否已收口（0 = 仍是并行分片，§3.1 的判据）
grep -c '^# of' $B14/gcc/gcc.sum

# 2) 14.4.0 当前 PASS / FAIL / XPASS（§3.2、§3.3 的数字）
grep -h -c '^PASS'    $B14/gcc*/gcc.sum | paste -sd+ | bc
grep -h    '^FAIL'    $B14/gcc*/gcc.sum | wc -l
grep -h    '^XPASS'   $B14/gcc*/gcc.sum | wc -l

# 3) 91 条 FAIL 有几条不是 guality（§3.3.1 的「0」）
grep -h '^FAIL' $B14/gcc*/gcc.sum | grep -vc 'gcc.dg/guality'

# 4) §3.3.0 的类别合计（会打 WARNING：行号不可引用，只取类别）
for d in gcc gcc1 gcc2 gcc3; do
  ALLOW_PARTIAL=1 tools/sum-fail-triage.sh $B14/$d/gcc.sum $B14/$d/gcc.log shard-$d
done | awk -F'\t' '/^(guality|xpass|excess|no-evidence|timeout|pytest)/{c[$1]++} END{for(k in c) print c[k], k}'

# 5) §二 的 15.3.0 自测（已收口，行号可引用）
tools/sum-fail-triage.sh $B15/gcc/gcc.sum $B15/gcc/gcc.log gcc-15.3.0
tools/sum-fail-triage.sh $B15/g++/g++.sum  $B15/g++/g++.log  g++-15.3.0
L=$R15/x86_64-pc-linux-gnu/libstdc++-v3/testsuite
tools/sum-fail-triage.sh $L/libstdc++.sum $L/libstdc++.log libstdc++-15.3.0

# 6) §3.3.1 的 XPASS 逐条相同
diff <(grep '^XPASS' $B15/gcc/gcc.sum | sed 's/^XPASS: //' | sort) \
     <(grep -h '^XPASS' $B14/gcc*/gcc.sum | sed 's/^XPASS: //' | sort)   # 期望：无输出

# 7) §4 的「链没进第 2/3 套件」
ls -d /mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/g++            # 期望：No such file
ls    /mnt/sda1/gccdev/gccs-build/14.4.0/x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.*  # 期望：无
cat   /home/nick/.gopi/sessions/01a251c5-702c-79f0-a3c7-abf211422f25/wrk/chain.log   # 期望：只有 cleaned 一行
```

**唯一不可复算的东西**：分片阶段的 `LOG-LINE`（工具在 `ALLOW_PARTIAL=1` 下仍会打印，
但合并后失效）。本文件因此**不引用任何分片行号**，只引用证据原文（值、字符串），
原文另外保全在 `<session>/1440-shard-judgement-lines.txt`。

---

## 六、`g++` / `libstdc++` 归类（待后续任务追加）

（本节由后续子任务填写，方法同 §一，工具同 `tools/sum-fail-triage.sh`。）
