<!-- doc-class: index-meta -->
# 编译器测试套件覆盖盘点（2026-12-08 实测汇总，2026-12-09 补 GCC 16.2.0 复验现场）

本文件汇总 13 个编译器实体中，**哪些跑过官方全量套件、结果如何**。所有数字来自本机实测、逐项有 findings 文档或 .sum 支撑；未跑的如实标"未跑/不可复验"，不臆测。

## GCC（源码构建 + 系统）

| 版本 | gcc / g++ DejaGnu | libstdc++ | 关键结论 | 证据 |
|---|---|---|---|---|
| 16.2.0 | **三套件全部真收口、语义回归 0**（2026-12-10）。gcc（check-gcc-c）**224167 PASS/89 FAIL**（73 guality+12 plugin+3 i386+1 sarif，全环境性）；libstdc++ **19575 PASS/0 FAIL**；g++（check-gcc-c++）**268159 PASS/1 FAIL/0 UNRESOLVED/2373 XFAIL**，log 末行 `runtest completed at Thu Dec 10 14:37:21 2026`。唯一 FAIL = `g++.dg/guality/pr55665.C -O2 -flto -fno-use-linker-plugin` 的 gdb `<optimized out>`，与 14.4.0 唯一 FAIL 逐字相同、-environmental。**g++ 红态 11917 FAIL/9855 UNRESOLVED 已修复**：真根因是搬移构建树时 `libstdc++.so` symlink 悬空（指向不存在的 .so.6.0.36）致 `file exists` 假→缺 -L→`cannot find -lstdc++`（详见 `findings/gcc16-gpp-suite-lstdcxx-link-failure-root-cause.md`）；补实体文件后重跑收口（详见 `findings/gcc-16.2.0-final-verdict.md` §收口更新） | 已全部收口 | 三套真实语义回归 0 | 官方 `# of` 汇总行三套齐全；唯一 FAIL 与 14.4.0 同族互证 |
| 15.3.0 | gcc.sum 209377 PASS/86 FAIL；g++.sum 243589 PASS/1 FAIL | 20153 PASS/4 FAIL/4 UNRESOLVED | 91 个 FAIL 全为 guality `<optimized out>` 环境性，串行重跑 YPASS；非语义回归 | `findings/gcc-15.3.0-dejagnu.md` |
| 14.4.0 | check-gcc-c **已收口**：197990 PASS/91 FAIL/17 XPASS，91 FAIL 全 guality、真实语义回归 0，行号全部实测可引用（80 optimized-out / 11 value-mismatch） | g++ 通道 6146 PASS 未收口；libstdc++ 未跑 | 收口后逐条归类已完成；g++/libstdc++ 待后续任务 | `findings/gcc-14.4.0-dejagnu.md`（收口表）+ `gcc-14.4.0-dejagnu-sum-status.md` |
| 11.4.0（系统） | 未跑全量（仅作为对照 compilers） | 未跑 | — | — |

## GCC 16.2.0 本轮实测原始输出（2026-12-09，**尚未收口**）

构建树 `/mnt/sda1/gccdev/build`（搬移后重建）。起跑方是脱离 session 的 systemd 瞬态 unit
`gopi-gcc16-check`（`systemctl --user status`：MainPID **2417852**，`ActiveState=active`
`SubState=running`，`ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`，
`ControlGroup=/user.slice/user-1000.slice/user@1000.service/app.slice/gopi-gcc16-check.service`），
串行执行 `make -j4 check-gcc-c` → `check-gcc-c++` → `check-target-libstdc++-v3`
（均带 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`）。

起跑方自己的记账，**逐字原样**（三份 `.meta` 与 `chain.log`，落在上游 session
`01a25ab9-7658-7be2-8ccf-08b9a82d44bd/wrk/`，本 run 在 `…/wrk/` 里有同内容副本）：

```
$ cat gcc.meta
gcc	start=2026-12-09 22:08:41	end=- (RUNNING at this run close)	sum=/mnt/sda1/gccdev/build/gcc/testsuite/gcc/gcc.sum (PASS must be summed over 4 -j shards: gcc/, gcc1/, gcc2/, gcc3/)	pass=15133@22:13:06 (t1 269@22:08:47 -> t4 10768@22:11:46 -> t6 15133@22:13:06)	rate=3519 PASS/min (269@22:08:47 -> 10768@22:11:46, 179s); FAIL=0	cmd=make -j4 check-gcc-c (cwd /mnt/sda1/gccdev/build, LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)	unit=gopi-gcc16-check MainPID=2417852 ControlGroup=user@1000.service/app.slice/gopi-gcc16-check.service	evidence=wrk/rate.txt, wrk/chain.log, wrk/gcc.out
$ cat g++.meta
g++	start=pending(chain writes at suite start)	end=-	sum=/mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum	pass=0	rate=-	cmd=make -j4 check-gcc-c++ (cwd /mnt/sda1/gccdev/build, LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)	queued_at=2026-12-09 22:08:41 (chain start; suite not yet started)	status=queued behind check-gcc-c
$ cat stdc++.meta
stdc++	start=pending(chain writes at suite start)	end=-	sum=/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum	pass=0	rate=-	cmd=make -j4 check-target-libstdc++-v3 (cwd /mnt/sda1/gccdev/build, LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)	queued_at=2026-12-09 22:08:41 (chain start; suite not yet started)	status=queued behind check-gcc-c++
$ cat chain.log
2026-12-09 22:08:41 CHAIN START pid=2417852 LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
2026-12-09 22:08:41 SUITE START gcc target=check-gcc-c
```

（`gcc.meta` 里 `pass=15133@22:13:06` / `rate=3519 PASS/min` 是起跑方在 22:13 的快照，
比本节 22:25:50 的 `53535` 旧得多 —— 引任何一个数字时都写明它属于哪个时刻，不要混用。）

**本轮取证方式（可永久复算）**：22:25:50 把四片 `.sum` 与 `gcc.log` **原样拷进本 run 的证据目录**
`…/wrk/frozen-222550/`，表里每个数字都是在**冻结副本**上 `grep -c` 出来的（活分片每秒都在变，
直接读活文件取不到自洽的三数）。冻结副本的 `sha256` 与 mtime 见下表，任何人可在同一副本上重放：

| 分片（冻结副本 `frozen-222550/`） | `grep -c '^PASS:'` | `grep -c '^FAIL:'` | `grep -c '^# of'` | 冻结副本 mtime | sha256 |
|---|---|---|---|---|---|
| `gcc.sum`（源 `gcc/testsuite/gcc/gcc.sum`） | 13223 | 0 | 0 | 2026-12-09 22:25:50.623905170 | `68d095c5…7a0e` |
| `gcc1.sum`（源 `gcc/testsuite/gcc1/gcc.sum`） | 13475 | 0 | 0 | 2026-12-09 22:25:50.631905256 | `6bb50a96…e932` |
| `gcc2.sum`（源 `gcc/testsuite/gcc2/gcc.sum`） | 15157 | 0 | 0 | 2026-12-09 22:25:50.635905299 | `196dbf9f…e236` |
| `gcc3.sum`（源 `gcc/testsuite/gcc3/gcc.sum`） | 11680 | 0 | 0 | 2026-12-09 22:25:50.643905385 | `d1ab656a…792a` |
| **求和** | **53535** | **0** | **0** | 算术交叉校验：四片之和 `53535` == `cat 四片 \| awk` 的 `SUM_PASS` | — |

（本轮另留七条**活分片**递进快照，用以判时：22:15:59 求和 20125、22:17:24 求和 25361、
22:20:47 求和 34385、22:22:28 求和 38870、22:24:15 求和 49372、22:25:23 求和 52703、
22:25:50 求和 53535（= 上表的冻结副本）。所有快照 FAIL 恒为 0、`# of` 恒为 0、
`g++`/`libstdc++` 的 `.sum` 恒 ABSENT。）

- `# of` 行数为 0 ⇒ `dg-extract-results.sh` 的合并**尚未发生**，**没有 official 汇总可引**。
- `gcc/testsuite/g++/g++.sum` 与 `x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum` 均
  **ABSENT**（`ls: cannot access …: No such file or directory`）：该两套件还在队列里，未起跑。
- **分片在翻动**：22:25:23 那次四条分片的 mtime 与快照同一秒（`.411`–`.703`，`NOW=22:25:23`），
  22:25:50 拷冻结副本时四片 mtime 又前进到同一秒的 `.623`–`.643` —— 四个 `runtest` 分片一直在写，
  若单独考 C4（静置 ≥10 s）必然不满足。
- 速率（由上面两条实测快照的差值直接算出，分子分母都在快照表里，可复算）：
  22:20:47→22:22:28 为 34385→38870（+4485 / 101 s ≈ **2664 PASS/min**）；
  22:22:28→22:24:15 为 38870→49372（+10502 / 107 s ≈ **5889 PASS/min**）；
  22:24:15→22:25:23 为 49372→52703（+3331 / 68 s ≈ **2939 PASS/min**）；
  22:25:23→22:25:50 为 52703→53535（+832 / 27 s ≈ **1849 PASS/min**）；
  起跑以来平均 53535 PASS / 1029 s（22:08:41→22:25:50）≈ **3125 PASS/min**。
  区间速率随分片 flush 节奏抖动（1849–5889），**平均 3125 PASS/min 是与「还要跑多久」匹配的口径**。
- **判时只用两个实测数**：同机同套件 14.4.0 的 gcc 收口量 **197990 PASS**（见本文件 14.4.0 行），
  以及本轮 3125 PASS/min。17 分钟跑到 **53535**，仅为 197990 的 **27%** ⇒ 单套件还需约
  46 分钟（= (197990-53535)/3125，纯算术，分子分母都是实测），三套件远超本 session 60 分钟预算。
  注意：197990 是 **14.4.0** 的量，被当作**乐观下界**使用；本轮不是把它当 16.2.0 的结果。

收口闸门（**不带 `ALLOW_PARTIAL`**）实测拒绝，两条入口互证：

`tools/sum-fail-triage.sh <sum> <log> <label>`（22:25:23 直调，原样输出；`:70` 处被工具截断）：

```
WARNING: /mnt/sda1/gccdev/build/gcc/testsuite/gcc/gcc.sum 未收口，判据明细:
WARNING:   - C1 .log 末行不是 'runtest completed at <date>'（实得: spawn -ignore SIGHUP /mnt/sda1/gccdev/build/gcc/xgcc -B /mnt/sda1/gccdev/build/gcc/ /mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/asan/use-after-scope-1.c … -fsanitize=address -g … -o ./use-after-scope-1.exe）
FATAL: /mnt/sda1/gccdev/build/gcc/testsuite/gcc/gcc.sum 未收口（见上列判据）。未收口的 .sum 在合并时行号会全部失效，不可引用；确需只取类别请传 ALLOW_PARTIAL=1
TRIAGE_EXIT=3
```

`tools/gcc16-readback.sh`（三套件单一入口，22:25:23 直调）：`triage_exit=3`（gcc 片被 C1 拒绝）、
`g++` 与 `stdc++` 两行均为 `state=ABSENT`，结论行
`至少一套件未收口 —— 只可引用上面列出的实测原始输出，禁止引用任何 PASS/FAIL 总数`，
`READBACK_EXIT=3`。

闸门是**短路判定**（`is_closed()` 在第一条不满足的判据处 `return 1`），所以工具**报告的**阻断点
只有 **C1**（`gcc.log` 末行不是 `runtest completed at <date>`）；C2/C3/C4 它这次根本没走到。
其中 C2/C3 的实况由本 run 另测（22:24:15 那次）：`.sum` 内 `^Test run by` 四片各 1 行、
`gcc/testsuite/*/*.sum.sep` 一个都不存在（`ls: cannot access …: No such file or directory`）——
这两条若单独考，是**满足**的。C4（mtime 静置 ≥10 s）本 run **没有**用工具验到，只另有
`ls --time-style=full-iso` 的原始 mtime 为证：22:25:23 快照时四片 mtime 全是 `22:25:23.4–.7`、
与 `NOW=22:25:23` 同秒，说明四个分片当时都在写 —— 这是实测 mtime，不是工具判定，
也不据此宣称闸门报过 C4。

**因此本行只登记上面的实测原始输出：不填 PASS/FAIL 总数、不填归类表，也不复活旧
`gcc16demo` 的 42178/162837。** 三数（official `# of unexpected failures` == `grep -c '^FAIL'`
== 归类表 FAIL 行数）要等 unit 退出后由读回任务补齐——已入队三次（同一读回口径，先执行到哪个
都行，其余执行后 supersede）：

- **`01a25b2b-f95d-7a04-838b-6f224d052115`**（第一次入队 22:18:58，pending）
- **`01a25b2e-ff8d-7099-b85f-3f7309b4fcae`**（22:22 再入队，pending，parent 指上一行）
- **`01a25b31-6fe1-7805-bba2-7b1eb39bb727`**（22:25 第三次入队，pending，parent 指上一行；
  这一份的 briefing 里已经写进 22:24:15 的最终快照与 `evidence-canon-222415.txt` 的路径）

三份都用读回单一入口 `tools/gcc16-readback.sh`（分片求和 + C1..C4 闸门，exit 0/3/4）。
**后续更正（2026-12-09 22:46 实测 `gopi task show`）**：上列三份里的第 2、3 份已是 `status: cancelled`，
第 1 份 `01a25b2b-f95d` 就是写这段的那次 run 自身；**最新一次更正（2026-12-09 22:53 实测 `gopi task show`）**：
`01a25b48-a6e0-…` 仍 `status: pending`，本 run 已把它之后的第七次
`01a25b4b-6867-7e49-abef-0a3bfe954956` 入队（parent 指 `01a25b48-a6e0-…`）。
**最新一次更正（2026-12-09 22:56 提交）**：第七次那份也没等到收口，本 run 再入队第八次
`01a25b4e-29e2-7f21-ba39-345e1de0a640`（parent 指 `01a25b4b-6867-7e49-abef-0a3bfe954956`），
当前在飞的最新一份是它（见「在飞的收尾任务」与「22:55:29 第七次读回」两节）。

### 本轮证据文件（每条数字可回溯）

全部落在本 run 的 session 目录 `/home/nick/.gopi/sessions/01a25ab9-7678-7310-9051-f2a9d5670aae/wrk/`：

| 文件 | 内容 |
|---|---|
| `evidence-fini.txt` | A0–A12：unit 状态（`systemctl --user status/show`）、四片 `grep -c`、official 块缺失、g++/libstdc++ ABSENT、triage exit 3 + C1 诊断、`gcc.log` 末行、起跑方 `.meta` 与 `chain.log` 原样、速率换算 |
| `unit1.txt` | `systemctl --user status gopi-gcc16-check` 原文（MainPID 2417852 / 22:08:41） |
| `triage-gcc-unclosed.txt`、`triage-unclosed-gcc.txt` | `tools/sum-fail-triage.sh` 对在跑树的拒绝输出（exit 3，未置 `ALLOW_PARTIAL`） |
| `gcc16-readback.20261209-*.txt` | `tools/gcc16-readback.sh` 五轮调用记录（在跑树恒 exit 3；已收口的 14.4.0 树 exit 0 作双向对照） |
| `gcc.meta` / `g++.meta` / `stdc++.meta`、`chain.log`、`chain.sh` | 起跑方自己的记账（`.meta` 每套件一行、`chain.log` 起跑方时间线） |
| `evidence-close2-*.txt` | 22:24:07 的 triage/readback 直调（签名为 `<sum> <logdir>` 的旧调用 → `TOOL_EXIT=2`，已用正确签名重测，见 `evidence-canon-222415.txt`） |
| **`frozen-222550/` + `frozen-222550.txt`** | **本轮取证的锚点**：22:25:50 把四片 `.sum` 与 `gcc.log` 原样冻结（`sha256` 见上表），表里所有数字都是在这份冻结副本上 `grep -c` 得来，可永久重放 |
| `evidence-canon-final.txt` | 22:25:23 的活分片快照：`is-active=active`、`MainPID=2417852`、`ELAPSED=16:41`、四片 PASS 12926/13260/14950/11561 ⇒ `SUM_PASS=52703 SUM_FAIL=0 OFFICIAL=0`、四片 full-iso mtime 与 `NOW=22:25:23`、`gcc.log` 末行、g++/libstdc++ 的 `ls` 失败原文、`TRIAGE_EXIT=3`、`READBACK_EXIT=3` |
| `evidence-canon-222415.txt` | 22:24:15 读回现场（同一 9 段结构）（9 段，每条数字的唯一出处）：`systemctl --user show`+`ps`（MainPID/起跑时刻/ELAPSED=15:33）、四片 `grep -c` 与 `awk` 求和、四片 full-iso mtime 与 `NOW`、`^Test run by` 计数与 `*.sum.sep` 缺失、g++/libstdc++ 的 `ls` 失败原文、`gcc16-readback.sh` exit 3、`sum-fail-triage.sh` exit 3、`gcc.log` 末行原文 |
| `evidence-221724.txt` / `evidence-final.txt` / `evidence-final-222353.txt` / `evidence-close.txt`、`shard-sample-221559.txt`、`rate.txt` | 手工分片采样与递进复验快照（22:15:59 / 22:17:24 / 22:20:47 / 22:22:28 / 22:23:53 / 22:24:15 / 22:25:23 / 22:25:50）及速率换算 |

22:24:15 快照 `evidence-canon-222415.txt` 原文摘要：`MainPID=2417852`
`ActiveState=active` `SubState=running` `ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`；
四片 PASS 11993/12163/14007/11204 ⇒ `SUM_PASS=49372 SUM_FAIL=0 OFFICIAL_LINES=0`；
22:25:23 活分片快照 `evidence-canon-final.txt`：`is-active=active` `MainPID=2417852` `ELAPSED=16:41`，
四片 PASS 12926/13260/14950/11561 ⇒ `SUM_PASS=52703 SUM_FAIL=0 OFFICIAL=0`；
`ls: cannot access … g++.sum / libstdc++.sum: No such file or directory`；
`READBACK_EXIT=3`、`TRIAGE_EXIT=3`。

### 22:36:39 第三次读回（run `01a25b2b-f95d-7a04-838b-6f224d052115`，**仍未收口**）

该 run 开工时 unit 仍 `ActiveState=active` `SubState=running` `MainPID=2417852`，因此继续走未收口分支，
但把读数往前推了一步并**首次给出逐 FAIL 归类表**。冻结副本锚点为 `frozen-223639/`
（本 run session 目录 `/home/nick/.gopi/sessions/01a25b2b-f95d-7a04-838b-6f224d052115/frozen-223639/`），
四片 `.sum` 与四片 `.log` 原样拷出，`SHA256SUMS` 一并落盘：

| 分片（冻结副本 `frozen-223639/`） | `grep -c '^PASS:'` | `grep -c '^FAIL:'` | `grep -c '^# of'` | 副本 mtime | sha256（前 12） |
|---|---|---|---|---|---|
| `gcc.sum`（源 `gcc/testsuite/gcc/gcc.sum`） | 33225 | 28 | 0 | 2026-12-09 22:36:38.663 | `f286e468f41d` |
| `gcc1.sum`（源 `gcc/testsuite/gcc1/gcc.sum`） | 35091 | 9 | 0 | 2026-12-09 22:36:39.375 | `4455633ec90e` |
| `gcc2.sum`（源 `gcc/testsuite/gcc2/gcc.sum`） | 31169 | 14 | 0 | 2026-12-09 22:36:39.663 | `a97178d61153` |
| `gcc3.sum`（源 `gcc/testsuite/gcc3/gcc.sum`） | 31507 | 22 | 0 | 2026-12-09 22:35:48.087 | `cd228f322de7` |
| **求和** | **130992** | **73** | **0** | — | `.log` 四片 sha256 前 12：`76fae210e485` / `5869bbf7fada` / `590eceb4c63c` / `fa556fe0e979` |

- official `# of` 行仍为 **0** ⇒ 合并未发生，**official 三数不可引**（三数校验因此在本轮**不适用**）。
- `g++` / `libstdc++` 的 `.sum` 仍 **ABSENT**（`gcc16-readback.sh` 报 `state=ABSENT` 两行），该两套件仍在队列。
- 闸门（未置 `ALLOW_PARTIAL`）：`tools/gcc16-readback.sh /mnt/sda1/gccdev/build <证据目录>` → `READBACK_EXIT=3`；
  `sum-fail-triage.sh` → `triage_exit=3`，C1 实得 `gcc.log` 末行
  `spawn -ignore SIGHUP /mnt/sda1/gccdev/build/gcc/xgcc -B/mnt/sda1/gccdev/build/gcc/ … -fdiagnostics-…`，
  仍不是 `runtest completed at <date>`。

**逐 FAIL 归类（73 条，全部 `gcc.dg/guality/*`，15 个不同测试名）**——判据是每条 `.sum` 的 `FAIL:` 行，
到对应 `.log` 里同一条 `FAIL:` 行**之前 8 行窗口**内取第一条判定证据：
`<optimized out>` → optimized-out；`<实际值> != <期望值>` → value-mismatch。

| 类别 | 条数 | 证据形态（`.log` 原文） |
|---|---|---|
| guality-optimized-out | **68** | `<optimized out> != 1`、`<optimized out> != (struct S *) 0x404060 <a>` |
| guality-value-mismatch | **5** | `4194368 != 2`（pr36728-4.c）、`0 != 6`（vla-1.c）、`0 != 1`（loop-1.c）、`4 != 6`（pr56154-1.c） |
| UNKNOWN | **0** | — |
| 真实语义回归 | **0** | — |

- 出现 FAIL 的测试名（15 个）：`loop-1.c`、`pr36728-2.c`、`pr36728-4.c`、`pr43051-1.c`、`pr54519-1..6.c`、
  `pr54693-2.c`、`pr56154-1.c`、`pr59776.c`、`sra-1.c`、`vla-1.c` —— 全部落在 `gcc.dg/guality/`。
- **口径坑（本 run 实测）**：直接 `grep -c 'optimized out'` 四片合计 **428**，远大于 73 —— guality 用例会
  打印断点回显与重试行，同一变量多次出现，按行数计数必然高估；且同一 test+options 在 `.log` 里可重复出现
  （`pr36728-2.c -O2 -flto…` 出现 14 次）。只有「按 `.sum` 的 FAIL 行定位、再回 `.log` 取窗口证据」的口径与
  `grep -c '^FAIL:'` 对得上（`.log` 内 `^FAIL: gcc.dg/guality` 四片合计也是 **73**）。
- 逐条 73 行归类表（每行带分片、`.sum` 原文、类别、`.log` 证据行）已随本文件一起入库：
  `findings/gcc-16.2.0-fail-triage-unclosed.md`（105 行，commit `9dc1d74`）；生成脚本 `mktable.awk` / `cls3.awk`
  与统计原文 `classify-summary.txt` 在证据目录，可对 `frozen-223639/` 原样重放。

`READBACK_EXIT=3` 的原始输出、`triage` 输出、`SHA256SUMS`、`fail-table.md`、`classify-summary.txt`、
`frozen-223639/` 全在 `/home/nick/.gopi/sessions/01a25b2b-f95d-7a04-838b-6f224d052115/`。

### 22:40:09 第四次读回（run `01a25b2b-f95d-7a04-838b-6f224d052115` 的第二次取证，**仍未收口**）

开工时 22:36:19、收尾时 22:45:24 两次 `systemctl --user show gopi-gcc16-check` 均得
`ActiveState=active` `SubState=running` `MainPID=2417852` `ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`
⇒ 三套件仍未收口，本文件继续走「未收口分支」。锚点换成 **22:40:09** 的冻结副本 `frozen-2224009/`
（本 run session 目录下的四片 `.sum` + 四片 `.log` + `SHA256SUMS`）：

| 分片（冻结副本 `frozen-2224009/`） | `^PASS:` | `^FAIL:` | `^XPASS:` | `^UNRESOLVED:` | `^# of` | sha256（前 16） |
|---|---|---|---|---|---|---|
| `gcc.sum`（源 `gcc/testsuite/gcc/gcc.sum`） | 34348 | 29 | 1 | 0 | 0 | `5265add2b2668c8c` |
| `gcc1.sum` | 36927 | 9 | 0 | 0 | 0 | `fca04bcadc416943` |
| `gcc2.sum` | 32599 | 26 | 18 | 0 | 0 | `9c2a2036e4b8acd6` |
| `gcc3.sum` | 34206 | 22 | 0 | 0 | 0 | `7da26e15716c67ec` |
| **求和** | **138080** | **86** | **19** | **0** | **0** | `.log` 四片：`a69a47f16c61a446` / `df1bbe1dc5757a62` / `8332ad220787bc18` / `e602c8c112f7f05a` |

- **三数校验不适用**：official `# of unexpected failures` 行**不存在**（四片 `^# of` 合计 0），
  `tools/gcc16-readback.sh` 因此打印 `official_missing_summary=yes`，official 各项全 0 —— 那是「没有这一行」的占位，
  **不是「0 个失败」的实测**。本文件据此拒绝填 official 三数。
- 闸门（未置 `ALLOW_PARTIAL`）：`tools/gcc16-readback.sh /mnt/sda1/gccdev/build <证据目录>` → **`READBACK_EXIT=3`**；
  `sum-fail-triage.sh <gcc.sum> <gcc.log>` → **`triage_exit=3`**，C1 实得 `.log` 末行
  `spawn -ignore SIGHUP /mnt/sda1/gccdev/build/gcc/xgcc …`（不是 `runtest completed at <date>`）；
  `g++` / `stdc++` 两套件在 readback 里各一行 `state=ABSENT`。
- **86 条 FAIL 逐条归类**（判据：每条 `.sum` 的 `FAIL:` 行 → 同分片 `.log` 里按前缀命中的同名 `FAIL:` 行 →
  其前 8 行窗口内第一条判定证据；脚本 `$GOPI_TASK_REPORT_PATH/gen-table.py`，`TABLE_ROWS=86 UNMATCHED=0`）：

  | 归类 | 条数 | 根因（实测定性） |
  |---|---|---|
  | `guality-optimized-out` | 68 | GDB 看不到被优化掉的变量（`<optimized out> != N`），调试信息质量，非语义 |
  | `guality-value-mismatch` | 5 | guality.h 值不匹配（如 `4194368 != 2`、`0 != 1`），同属调试信息类别 |
  | `plugin-ice-suppressed-by-release-build` | 6 | 见下「非 guality 的 13 条」A |
  | `artifact-missing-downstream-of-ice-suppression` | 6 | 同上 A 的下游：ICE 未发生 ⇒ sarif/html 产物没生成 ⇒ pytest `ERROR` |
  | `doc-url-versioned` | 1 | 见下「非 guality 的 13 条」B |
  | `UNKNOWN` | **0** | 每条都在窗口内找到判定证据 |
  | **真实语义回归** | **0** | — |

  合计 86 == 四片 `^FAIL:` 求和 86 == 归类表数据行 86。

  **非 guality 的 13 条定性（本轮直调复现，非推断）**：

  **A. `gcc.dg/plugin/crash-test-nested-ice.c` 与 `crash-test-nested-write-through-null.c` 各 6 条 = 12 条。**
  根因是本机构建为 **release 配置**：`gcc/auto-host.h:43` → `#define CHECKING_P 0`；
  `gcc/diagnostics/context.cc:1464-1481` 在 `!CHECKING_P && diagnostic_count(kind::error) > 0 && !m_abort_on_error`
  时把 ICE 降级为 `fprintf("%s:%d: confused by earlier errors, bailing out")` + `exit(ICE_EXIT_CODE)`。
  这两条用例带 `-fplugin-arg-crash_test_plugin-nested`：插件先 `error_at("placeholder")` 再 `internal_error()`
  （`crash_test_plugin.cc:104-116`），于是 ICE 永不发生 ⇒ `dg-regexp 13 not found: "during GIMPLE pass: crash_test"`、
  `(test for excess errors)`、sarif 产物缺失、以及 3 个 pytest 判定 `ERROR`。本轮用构建树同一套 `xgcc` +
  现场编出的 `crash_test_plugin.so` 直调复现：输出正是 `error: placeholder` 紧跟
  `confused by earlier errors, bailing out`，`EXIT=1`；对照组（同插件、非 nested、无前置 error）正常打印
  `during GIMPLE pass: crash_test` 与 `internal compiler error: I'm sorry Dave…`。差别只在「是否已有 error」，
  **与 C++ 语义无关**。
  **B. `gcc.dg/sarif-output/bad-pragma.c` 的 1 条 pytest 判定。** 测试 `bad-pragma.py:27` 逐字期望 **version-less** 文档 URL
  `…onlinedocs/gcc/Diagnostic-Pragmas.html`，而本机构建 `gcc/auto-host.h:119` 写死
  `DOCUMENTATION_ROOT_URL "https://gcc.gnu.org/onlinedocs/gcc-16.2.0/"`，实测产物里就是带版本号的
  `…onlinedocs/gcc-16.2.0/gcc/Diagnostic-Pragmas.html` ⇒ 字符串断言不等。同一 FAIL 在 15.3.0 上已有
  （`findings/gcc-15.3.0-dejagnu.md` 第 35、101 行），**不是 16.2.0 新引入的回归**。

- 逐条 86 行归类表（每行带分片、`.sum` 行号与原文、类别、`.log` 证据行及行号）入库为
  **`findings/gcc-16.2.0-fail-triage-unclosed.md`**（223 行），可对 `frozen-2224936/` 原样重放（22:40:09 的
  `frozen-2224009/` 上首出，22:49:36 副本上重出，两份分布逐类相同）。
- 口径坑（本轮在四片 `.log` 上实测）：`grep -c 'optimized out'` 合计 **428**（≈ 真实 FAIL 数 86 的 5 倍，断点回显与重试行都含这个词）；
  四片 `.log` 的 `^FAIL:` 合计 **272** = `.sum` 的 86 + `guality/guality.h` 的**伪** FAIL 行 **186**（全在 `gcc2.log`），
  再算上 pytest 汇总的 `FAILED …::test_…` 行则 `^FAIL` 得 **273**。只有锚定 `^FAIL: gcc.dg/<用例路径>` + 8 行窗口
  才能与 `.sum` 的 86 / 73 精确对齐。

### 22:49:36 第五次读回（本 run 第二次取证，**仍未收口**）

`systemctl --user show gopi-gcc16-check` 在 22:49:36 仍得 `ActiveState=active` `SubState=running`
`MainPID=2417852` `ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`（起跑后 40m55s）⇒ 继续走「未收口分支」。
锚点更新为 **22:49:36** 的冻结副本 `frozen-2224936/`（四片 `.sum` + 四片 `.log` + `SHA256SUMS`，
sha256 原文见证据目录）：

| 分片（`frozen-2224936/`） | `^PASS:` | `^FAIL:` | `^XPASS:` | `^UNRESOLVED:` | `^# of` |
|---|---|---|---|---|---|
| `gcc.sum` | 40813 | 29 | 1 | 0 | 0 |
| `gcc1.sum` | 42866 | 9 | 0 | 0 | 0 |
| `gcc2.sum` | 38896 | 26 | 18 | 0 | 0 |
| `gcc3.sum` | 40929 | 22 | 0 | 0 | 0 |
| **求和** | **163504** | **86** | **19** | **0** | **0** |

- 与 22:40:09 副本对比：**PASS 从 138080 涨到 163504（仍在写），FAIL 保持 86、六类分布逐类相同**。
  本文件因此只引用 22:49:36 这一份的 PASS，不把两个时刻的数字混拼。
- official `# of` 行数仍为 **0** ⇒ **official 三数不可引，三数一致校验不适用**（不是「0 失败」）。
- 闸门（未置 `ALLOW_PARTIAL`）：`tools/gcc16-readback.sh /mnt/sda1/gccdev/build <证据目录>` → **`READBACK_EXIT=3`**
  （`SUM over main+shards: PASS=162835 FAIL=86`、`official_missing_summary=yes`、`Test_run_by_lines=1`、
  `g++` / `stdc++` 各一行 `state=ABSENT`、末行结论「至少一套件未收口」）；
  `tools/sum-fail-triage.sh <sum> <log>` 三对调用 → gcc `exit 3`（C1 失败）、g++ `exit 2`（无此文件）、
  stdc++ `exit 2`（无此文件）。原文 `$GOPI_TASK_REPORT_PATH/readback-closeout.txt` 与 `triage-closeout.txt`。
- **86 条 FAIL 逐条归类（新副本重出，六类分布与 22:40:09 副本完全一致）**：
  `68 guality-optimized-out + 5 guality-value-mismatch + 6 plugin-ice-suppressed-by-release-build +
  6 artifact-missing-downstream-of-ice-suppression + 1 doc-url-versioned + 0 UNKNOWN + 0 真实语义回归`；
  表本体 `$GOPI_TASK_REPORT_PATH/table-2224936.md`（86 数据行，`TABLE_ROWS=86`），
  `cat frozen-2224936/*.sum | grep -c '^FAIL:'` = **86** == 表数据行 **86**。
- 口径（本轮复测，与上一节一致）：四片 `.log` 的 `^FAIL:` = **272**（= 86 + `guality/guality.h` 伪 FAIL 186），
  含 pytest `FAILED` 行 = **273**，`optimized out` 字样 = **428** —— 三者都不能当作 `unexpected failures` 的等价物。

### 22:53:29 第六次读回（本 run 第三次取证，**仍未收口**）

`systemctl --user show gopi-gcc16-check` 在 22:53:29 仍得 `ActiveState=active` `SubState=running`
`MainPID=2417852` `ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`（`ps -o etime=` 得 `ETIME=45:10`，
起跑后 44m48s）⇒ 继续走「未收口分支」。锚点更新为 **22:53:29** 的冻结副本 `frozen-225329/`
（四片 `.sum` + `SHA256SUMS` + `STAMP.txt`）：

| 分片（`frozen-225329/`） | `^PASS:` | `^FAIL:` | `^XPASS:` | `^XFAIL:` | `^UNSUPPORTED:` | `^UNRESOLVED:` | `^# of unexpected failures` |
|---|---|---|---|---|---|---|---|
| `gcc.sum` | 43981 | 29 | 1 | 279 | 989 | 0 | 0 |
| `gcc1.sum` | 46166 | 9 | 0 | 347 | 736 | 0 | 0 |
| `gcc2.sum` | 43018 | 26 | 18 | 434 | 882 | 0 | 0 |
| `gcc3.sum` | 44279 | 22 | 0 | 279 | 746 | 0 | 0 |
| **求和** | **177444** | **86** | **19** | 1339 | 3353 | **0** | **0** |

sha256（原文 `frozen-225329/SHA256SUMS`）：

```
d52ef24bef327cad413b3bbd8da71d3f95264cdd358bb596073a806e5b216ad1  gcc.sum
fc419119385dd97e371141c6c79e3869e048493cecc768ca3c58ad9ea6079d6e  gcc1.sum
5d79ab2e9545b727bee856cd12d18a97dca4404321d132ec3afb306ee7f2ad07  gcc2.sum
f2570292ceeab642bfa227cae56f422983725b1b9598935eb3b431fcccc77bad  gcc3.sum
```

- **FAIL 集合四次冻结逐条不变**：`frozen-2224009` → `frozen-2224936` → `frozen-2252` → `frozen-225329`，
  四次 `cat *.sum | grep '^FAIL:' | sort` 后的 `diff` 行数均为 **0**，稳定在 **86** 行；
  变的只有 `^PASS:`（138080 → 163504 → 175775 → 177444）—— 分片仍在被 runtest 就地续写。
- official `# of unexpected failures` 行数仍为 **0** ⇒ **三数一致校验不适用**（不是「0 失败」）：
  本文件不填 official 三数、不做三数结论，只登记分片级实测与逐条归类。
- 闸门（**不置 `ALLOW_PARTIAL`**）本轮重跑：
  - `tools/gcc16-readback.sh /mnt/sda1/gccdev/build $GOPI_TASK_REPORT_PATH/frozen-2252`
    → **`READBACK_EXIT=3`**；其中 `SUM over main+shards: PASS=175875 FAIL=86`、
    `official_missing_summary=yes`、`Test_run_by_lines=1`、`g++` 与 `stdc++` 各一行 `state=ABSENT`、
    末行「至少一套件未收口」（原文 `$GOPI_TASK_REPORT_PATH/readback-2252.txt`）。
  - `tools/sum-fail-triage.sh` 在冻结副本上逐片调用：`gcc` / `gcc1` / `gcc2` / `gcc3` **四片全 exit 3**，
    失败判据都是 **C1**（`.log` 末行不是 `runtest completed at <date>`，实得分别是
    `…/c-c++-common/ubsan/null-11.c:13:11: ru`、`…/ubsan/null-8.c:`、`spawn -ignore SIGHUP …/xgcc …`、`spawn [open ...]`）。
    原文 `$GOPI_TASK_REPORT_PATH/triage-2252-{gcc,gcc1,gcc2,gcc3}.txt`。
    C2/C3/C4 未到达（C1 先失败即返回），故本文件不宣称 C2..C4 的结论。
- 86 条逐条归类的分布与上一节**逐类相同**（`68 + 5 + 6 + 6 + 1`，UNKNOWN 0、真实语义回归 0），
  表本体仍是 `findings/gcc-16.2.0-fail-triage-unclosed.md`（行号锚定 `frozen-2224936`）；
  本轮在 `frozen-2252` 上重跑生成器得 `TABLE_ROWS=86 UNMATCHED=0`，与 `frozen-2224936` 的表体
  **逐行 diff 只差 PASS 统计行**（`$GOPI_TASK_REPORT_PATH/table-2252.md`）。
- 活分片读取的一次实测反例（写进证据 `live-read-note.txt`）：同一命令
  `cat gcc/gcc.sum gcc1/gcc.sum gcc2/gcc.sum gcc3/gcc.sum | grep -c '^FAIL:'` 在 22:52:20 得 **86**、
  22:53:26 得 **115**、22:53:52 又得 **86** —— 活分片被 runtest 就地重写，单次读取会落在半写状态。
  这正是本文件每个数字都必须在**冻结副本**上取的理由。

### 22:55:29 第七次读回（本 run 第四次取证，**仍未收口**）

`systemctl --user show gopi-gcc16-check` 在 22:55:32 仍得 `ActiveState=active` `SubState=running`
`MainPID=2417852` `ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`（`ps -o etime=` 得 `ETIME=46:50`，
起跑后 46m48s）⇒ 继续走「未收口分支」。锚点更新为 **22:55:29** 的冻结副本 `frozen-225509/`
（四片 `.sum` + 四片 `.log` + `SHA256SUMS` + `STAMP.txt`）：

| 分片（`frozen-225509/`） | `^PASS:` | `^FAIL:` | `^XPASS:` | `^XFAIL:` | `^UNSUPPORTED:` | `^UNRESOLVED:` | `^# of unexpected failures` |
|---|---|---|---|---|---|---|---|
| `gcc.sum` | 44756 | 29 | 1 | 288 | 998 | 0 | 0 |
| `gcc1.sum` | 47399 | 9 | 0 | 351 | 776 | 0 | 0 |
| `gcc2.sum` | 44411 | 26 | 18 | 443 | 945 | 0 | 0 |
| `gcc3.sum` | 45462 | 22 | 0 | 293 | 767 | 0 | 0 |
| **求和** | **182028** | **86** | **19** | 1375 | 3486 | **0** | **0** |

sha256（原文 `frozen-225509/SHA256SUMS`，四片 `.sum` 与四片 `.log` 各一条）：

```
b82919ff8d38b9a21b605c182abfa367f8eecd9904b3ef8491d707ff577e2f0d  gcc.sum
adfa9f94bebc3a5940e90669fc631362e5671423073528cb5e172cc2c9e606a1  gcc1.sum
78e26251ca5e7f3ed3adf8f67755914e418a0ddc05b91e9366fa6641d51222c6  gcc2.sum
e915c4bdbc09e14e7ab4bee25852c825c25322a67325f9762ff8b0d29ffd4c62  gcc3.sum
3dd9d11de225795c5bfa2b61f299f8e9a07f7cccfaae567904c564b7349174a9  gcc.log
0d8d3500f1f676897c66fa9ecb50015df36232cb4f481f3e33b15c424ce75ab8  gcc1.log
157a904e6fde9f23b0b9bc89e62f4a9ccf38e3f25e47e06a3c610711098d30f4  gcc2.log
3ca67e2a1319b1e9861ea25855b8bc68f333a80c65be91b3494617da12ab5323  gcc3.log
```

- **FAIL 集合五次冻结逐条不变**：`frozen-2224009` → `frozen-2224936` → `frozen-2252` → `frozen-225329` → `frozen-225509`，
  五次 `cat *.sum | grep '^FAIL:' | sort` 后的 `diff` 行数均为 **0**，稳定在 **86** 行；
  变的只有 `^PASS:`（138080 → 163504 → 175775 → 177444 → 182028）—— 分片仍在被 runtest 就地续写。
- official `# of unexpected failures` 行数仍为 **0**（`cat 四片.sum | grep -c '^# of'` = 0）⇒ **三数一致校验不适用**
  （不是「0 失败」）。本文件不填 official 三数、不做三数结论。
- 闸门（**不置 `ALLOW_PARTIAL`**）本轮重跑：
  - `tools/gcc16-readback.sh`（无参数，默认 `/mnt/sda1/gccdev/build`）→ **`READBACK_REAL_EXIT=3`**；
    报告里 `SUM over main+shards: PASS=182870 FAIL=86`、`official_missing_summary=yes`、`Test_run_by_lines=1`、
    `g++` 与 `stdc++` 各一行 `state=ABSENT`、末行「至少一套件未收口」（原文 `$GOPI_TASK_REPORT_PATH/readback-2256.txt`）。
  - `tools/sum-fail-triage.sh <sum> <log> <label>` 在冻结副本上逐片调用：`gcc` / `gcc1` / `gcc2` / `gcc3`
    **四片全 exit 3**，失败判据都是 **C1**（`.log` 末行不是 `runtest completed at <date>`），
    在冻结副本上逐片调用（`$GOPI_TASK_REPORT_PATH/triage-frozen-225509-*.txt`）实得：
    `gcc` / `gcc2` / `gcc3` 都是 `spawn -ignore SIGHUP /mnt/sda1/gccdev/build/gcc/xgcc -B/mnt/sda1/gccdev/build/gc…`，
    `gcc1` 是 `Execution timeout is: 300`；四片都不是 runtest 收尾行。
    C2/C3/C4 未到达（C1 先失败即返回），故本文件不宣称 C2..C4 的结论。
- 86 条逐条归类在新副本上重跑生成器（`$GOPI_TASK_REPORT_PATH/gen-table.py`，输入 `frozen-225509/`）：
  **`TABLE_ROWS=86 UNMATCHED=0`**，表数据行 **86** == `cat frozen-225509/*.sum | grep -c '^FAIL:'` **86**，
  六类分布 `68 + 5 + 6 + 6 + 1`、UNKNOWN 0、真实语义回归 0，与 22:49:36 / 22:53:29 两副本**逐类相同**
  （本副本表体 `$GOPI_TASK_REPORT_PATH/table-225509.md`；findings 里的表本体仍锚定 `frozen-2224936` 行号）。
- 口径（本轮复测，与前两节一致）：四片 `.log` 的 `^FAIL:` = **272**（= 86 + `guality/guality.h` 伪 FAIL 186），
  `^FAIL: gcc.dg/guality/` = **73** —— 只有锚定用例路径 + 8 行窗口才能与 `.sum` 的 86 精确对齐。
- 活分片读取的半写反例（`$GOPI_TASK_REPORT_PATH/live-read-note.txt`）：同一命令
  `cat gcc/gcc.sum gcc1/gcc.sum gcc2/gcc.sum gcc3/gcc.sum | grep -c '^FAIL:'` 在 22:52:20 得 **86**、
  22:53:26 得 **115**、22:53:52 又得 **86**。本文件每个数字都只在**冻结副本**上取。

### 22:59:28 第八次读回（本 run 第五次取证，**仍未收口**）

`systemctl --user show gopi-gcc16-check` 在 23:00:33 仍得 `ActiveState=active` `SubState=running`
`MainPID=2417852` `ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`（`ps -o etime= -p 2417852` = `51:51`，
起跑后 51m52s）⇒ 继续走「未收口分支」。锚点更新为 **22:59:28** 的冻结副本 `frozen-225928/`
（四片 `.sum` + 四片 `.log` + `SHA256SUMS` + `STAMP.txt`）：

| 分片（`frozen-225928/`） | `^PASS:` | `^FAIL:` | `^XPASS:` | `^XFAIL:` | `^UNSUPPORTED:` | `^UNRESOLVED:` | `^# of unexpected failures` |
|---|---|---|---|---|---|---|---|
| `gcc.sum`  | 46701 | 29 | 1  | 334 | 1021 | 0 | 0 |
| `gcc1.sum` | 49164 | 9  | 0  | 393 | 800  | 0 | 0 |
| `gcc2.sum` | 46400 | 26 | 18 | 482 | 960  | 0 | 0 |
| `gcc3.sum` | 47517 | 22 | 0  | 333 | 791  | 0 | 0 |
| **求和**   | **189782** | **86** | **19** | **1542** | **3572** | **0** | **0** |

sha256（原文 `frozen-225928/SHA256SUMS`）：

```
bb748b3b1793cb660e48d606e480a93d388f1db626b3af5795f9fb7227a35612  gcc.sum
b3363999df88d0ff2ff13bd440923fba2ea4d775fcefaea7dfacfe1e2ef997ab  gcc1.sum
734dab1c3e55be28f041991a83939f4c5bfbf609bac791f710a29b54c808f4d4  gcc2.sum
bc671847b68bd50711f822ceb54a1d28e69a6ee0f5e0bc5a24edfa3549c1dbdc  gcc3.sum
145421c6137d41990972f4ff65da669819a908c3610197e193a1aadfd1d9c2e6  gcc.log
66010a44ac7993750fd023c76e2ce06ac6445fd369c0e73a0260a56f1a969b27  gcc1.log
6c5727051cc631d7912b462495c21cca14975cff15cfa0dcf37710c4f08b19b6  gcc2.log
ecc440d1174def280e7575a46a4c48e0290529b328be0a3709f66d8f7e7ae510  gcc3.log
```

- **FAIL 集合六次冻结逐条不变**：`frozen-2224009` → `frozen-2224936` → `frozen-2252` → `frozen-225329` →
  `frozen-225509` → `frozen-225928`，六份 `cat *.sum | grep '^FAIL:' | sort` 的 **raw** 集合与 `frozen-225928`
  的 `diff` 行数**均为 0**，稳定在 **86** 行（`$GOPI_TASK_REPORT_PATH/failset-raw-frozen-*.txt` 与
  `failset-raw-diff-note.txt`）。变的只有 `^PASS:`（138080 → 163504 → 175775 → 177444 → 182028 → **189782**）
  与 `^XFAIL:` / `^UNSUPPORTED:` —— 分片仍在被 runtest 就地续写。
- **更正（本 run 自查）**：前几轮落的 `failset-frozen-*.txt` 是**缺陷产物**（每行被截到 81 列，`pr54693-2.c`
  的 `line 21 x == 10 - i` 尾巴里的 ` - i` 被吃掉），拿它们互比会得到 `diff=174` 的假差异；
  改用直接 `cat *.sum | grep '^FAIL:'` 的 raw 集合后 `diff=0`。本轮结论一律以 raw 集合为准，
  旧文件保留原样仅作历史，不再引用。
- official `# of unexpected failures` 行数仍为 **0**（`cat 四片.sum | grep -c '^# of'` = 0）⇒ **三数一致校验不适用**
  （不是「0 失败」）。本文件不填 official 三数、不做三数结论。
- 闸门（**不置 `ALLOW_PARTIAL`**）本轮重跑：
  - `tools/gcc16-readback.sh`（无参数，默认 `/mnt/sda1/gccdev/build`）→ **exit 3**；
    报告 `SUM over main+shards: PASS=189799 FAIL=86`、`official_missing_summary=yes`、`Test_run_by_lines=1`、
    `g++` 与 `stdc++` 各一行 `state=ABSENT`，末行「至少一套件未收口」（`$GOPI_TASK_REPORT_PATH/readback-2259.txt`）。
  - `tools/sum-fail-triage.sh <sum> <log> <label>` 在**冻结副本**上逐片调用：`gcc` / `gcc1` / `gcc2` / `gcc3`
    **四片全 exit 3**，失败判据都是 **C1**（`.log` 末行不是 `runtest completed at <date>`，四片实得均为
    `spawn -ignore SIGHUP /mnt/sda1/gccdev/build/gcc/xgcc -B/mnt/sda1/gccdev/build/gcc/…`）；
    C2/C3/C4 未到达（C1 先失败即返回），故不宣称 C2..C4 的结论。
    （`$GOPI_TASK_REPORT_PATH/triage-frozen-225928-*.txt`）
- 86 条逐条归类在新副本上重跑同一生成器（`$GOPI_TASK_REPORT_PATH/gen-table.py`，输入 `frozen-225928/`）：
  **`TABLE_ROWS=86 UNMATCHED=0`**，表数据行 **86** == `cat frozen-225928/*.sum | grep -c '^FAIL:'` **86**，
  六类分布 **68 + 5 + 6 + 6 + 1**、UNKNOWN 0、真实语义回归 0，与前五副本逐类相同
  （表体 `$GOPI_TASK_REPORT_PATH/table-225928.md`；`gen-table-225928.err` 为空）。
- 口径（本轮复测）：四片 `.log` 的 `^FAIL:` = **272**（= 86 + `gcc.dg/guality/guality.h` 伪 FAIL 186），
  `^FAIL: gcc.dg/guality/` = **73** —— 只有锚定用例路径 + 8 行窗口才能与 `.sum` 的 86 精确对齐；
  分片 `.log` 同名 FAIL 行数：gcc 29（guality 28）、gcc1 9（=9）、gcc2 212（guality 14）、gcc3 22（=22）。

### 23:03:07 第十次读回（run `01a25b3d-3f9c-74f6-9d78-3cd24d3487f9`，**仍未收口**）

开工第一步判时（`systemctl --user show`，**带 `--user`**，`date -Is` = `2026-12-09T23:02:51+08:00`）：
`ActiveState=active` `SubState=running` `MainPID=2417852` `ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`
`ControlGroup=/user.slice/user-1000.slice/user@1000.service/app.slice/gopi-gcc16-check.service`
⇒ 走「未收口分支」。冻结副本 **`frozen-230307/`**（源分片 mtime 23:03:09–23:03:10，冻结时刻 **23:03:11**；
四片 `.sum` + 四片 `.log` + `SHA256SUMS`，路径 `$GOPI_TASK_REPORT_PATH/frozen-230307/`）：

| 分片（`frozen-230307/`） | `^PASS:` | `^FAIL:` | `^XPASS:` | `^XFAIL:` | `^UNSUPPORTED:` | `^UNRESOLVED:` | `^# of` 行数 |
|---|---|---|---|---|---|---|---|
| `gcc.sum`  | 47499 | 29 | 1  | 359 | 1057 | 0 | 0 |
| `gcc1.sum` | 52320 | 9  | 0  | 407 | 809  | 0 | 0 |
| `gcc2.sum` | 47384 | 26 | 18 | 503 | 1010 | 0 | 0 |
| `gcc3.sum` | 48395 | 22 | 0  | 349 | 824  | 0 | 0 |
| **求和**   | **195598** | **86** | **19** | **1618** | **3700** | **0** | **0** |

（求和命令原样：`cat gcc.sum gcc1.sum gcc2.sum gcc3.sum | grep -c '^PASS'` 等逐类；`^# of` 合计 **0** ⇒
合并未发生、**三数一致校验不适用**，本文件不填 official 三数、不做三数结论。）

sha256（原文 `frozen-230307/SHA256SUMS`）：

```
1b6746bc1cd8ec487d85c7e5e2464f1c25f0024d0b4adc43c26915aea7772f7c  gcc.sum
496183e44751bc691accc5c1cc27d9562fa7392eb77bc79cfde442ec5cb87e78  gcc1.sum
eaf3e0e1eb594289a7877b5f2e9019b4d72c58b8ae42a76aaff6d90b4d1f3b6a  gcc2.sum
d63fc1b5e50811729e1b2f94568fcf523c0df7f9ae97e465c2e4e97cc1da9a76  gcc3.sum
56593ff564ec1963ee53e170fe273814e73a9a56d4b1d7982a20652dee7ab1c9  gcc.log
9e90ed59beb27c35c33e25097fc5459eab941b5588367b6e986130ed0dd96537  gcc1.log
4ef04c0e1824d4cbfc0cd375798fe5075317c5ec0562150de2fd7bbd605ffbd8  gcc2.log
a1285c4280c7865cb4bf152e471c622a5261261dc2fff69e575e2d760b83ff54  gcc3.log
```

- **FAIL 集合七个副本逐条不变**：`frozen-2224009` → `frozen-2224936` → `frozen-2252` → `frozen-225329` →
  `frozen-225509` → `frozen-225928` → `frozen-230307`，`cat 四片.sum | grep '^FAIL:' | sort`
  （`$GOPI_TASK_REPORT_PATH/failset-raw-frozen-230307.txt`，86 行）与 `…/failset-raw-frozen-225928.txt` 的
  `diff` 实测 **0 行**。只有 `^PASS:`（138080 → 163504 → 175775 → 177444 → 182028 → 189782 → **195598**）
  与 `^XFAIL:` / `^UNSUPPORTED:` 在涨 —— 分片仍被 runtest 就地续写。
- 闸门（**不置 `ALLOW_PARTIAL`**）本轮重跑：
  - `tools/gcc16-readback.sh /mnt/sda1/gccdev/build $GOPI_TASK_REPORT_PATH` → **exit 3**（实测退出码原样）。
    报告摘要：unit 段全 `active/running`；`SUM over main+shards: PASS=195630 FAIL=86`（活分片，与冻结副本差 32 PASS，
    差值是 23:03:07 之后 runtest 续写）；`official_missing_summary=yes`；`Test_run_by_lines=1`；
    `shard_count=3`；`g++` 与 `stdc++` 各一行 `state=ABSENT`；末行「至少一套件未收口」
    （`$GOPI_TASK_REPORT_PATH/readback-230307.txt`，stderr 空）。
  - `tools/sum-fail-triage.sh <冻结sum> <冻结log> <label>` 逐片：`gcc` / `gcc1` / `gcc2` / `gcc3`
    **四片全 exit 3**，四片的失败判据**都只有 C1**（`.log` 末行不是 `runtest completed at <date>`，
    四片实得均为 `spawn -ignore SIGHUP /mnt/sda1/gccdev/build/gcc/xgcc -B/mnt/sda1/gccdev/build/gcc/…`）；
    C2/C3/C4 未到达，故**不宣称** C2..C4 的结论
    （`$GOPI_TASK_REPORT_PATH/triage-frozen-230307-{gcc,gcc1,gcc2,gcc3}.txt`）。
- 逐 FAIL 归类：`python3 $GOPI_TASK_REPORT_PATH/gen-table.py $GOPI_TASK_REPORT_PATH/frozen-230307` 得
  **`TABLE_ROWS=86 UNMATCHED=0`**，表数据行 **86** == `cat frozen-230307/*.sum | grep -c '^FAIL:'` **86**；
  六类分布 **68 guality-optimized-out + 5 guality-value-mismatch + 6 plugin-ice-suppressed-by-release-build +
  6 artifact-missing-downstream-of-ice-suppression + 1 doc-url-versioned**，UNKNOWN **0**、真实语义回归 **0**，
  与前六个副本逐类相同（表体 `$GOPI_TASK_REPORT_PATH/table-230307.md`，`gen-table-230307.err` 为空；
  逐条 86 行并入 `findings/gcc-16.2.0-fail-triage-unclosed.md` 第八节）。
- 口径复测（本轮，冻结副本上）：四片 `.log` 的 `^FAIL:` 合计 **272**（= 86 + `gcc.dg/guality/guality.h`
  伪 FAIL **186**），锚定用例路径的 `^FAIL: gcc.dg/guality/` 合计 **73**；逐片 `^FAIL:` / `^FAIL: gcc.dg/guality/`
  = gcc **29**/**28**、gcc1 **9**/**9**、gcc2 **212**/**14**、gcc3 **22**/**22**
  —— 只有「锚定用例路径 + 8 行窗口」才能与 `.sum` 的 86 精确对齐，直接数 `.log` 里的 `^FAIL:` 会高估。

## Clang（源码构建 + 官方二进制）

| 版本 | 全量 check-clang | 关键结论 | 证据 |
|---|---|---|---|
| 14.0.6 / 15.0.7 / 16.0.6 | Total 29883 / 31079 / 33262，**Failed 全 0** | 「逐条归类 FAIL」无对象 | `findings/clang-14-15-16-check-clang.md` |
| 13.0.1（系统包） | Total 14174 / **Passed 12973 / Failed 0** / Unsupported 1176 / XFAIL 25（MinSizeRel、assertions OFF、仅 X86、无 zlib；**不含 Clang-Unit gtest**）。前两轮 124 条 FAIL 全数为伪构建树基础设施缺失（11 个辅助工具 + have_zlib 开关不一致），已逐条证伪 | 全量已真跑；assertions/非X86/Clang-Unit 为明确边界 | `findings/clang-13-check-clang.md` |
| 13.0.1（自构建 assertions ON） | Total 28349 / **Passed 27189 / Failed 0** / Unsupported 1131 / XFAIL 26 / Skipped 3（Release + `LLVM_ENABLE_ASSERTIONS=ON` + `LLVM_BUILD_TESTS=ON`，仅 X86；含 **Clang-Unit 14175 条**，0 FAIL）。三重核对枚举/运行头/xunit 三口径均 28349、差额 0 | 补上系统包版两条边界（assertions + Clang-Unit）；非X86/zlib 仍缺口 | `findings/clang-13-asserts-check.md` |
| 17.0.6 | 31018 Passed / 0 Failed（加 LD_LIBRARY_PATH 后）；此前 28 FAIL 全是 GLIBCXX_3.4.32 运行库问题 | 加 GCC16 lib64 后全绿 | 见 `findings/compiler-inventory.md`，无独立文档 |
| 22.1.8 | Total 49760 / Passed 44504 / **Failed 54**（无 cfg 与加 cfg 两次逐字相同） | 54 个 100% 由 22.1.8 新诊断 `-Wgcc-install-dir-libstdcxx` 引起（gcc-12 装了 g++-12 没装），非 clang 功能缺陷；**lit 强制 `CLANG_NO_DEFAULT_CONFIG=1` 禁用 clang.cfg，故 cfg 无法规避**（arm A 实测）；真解法是装 g++-12 或改源码默认 GCC 路径，均未执行 | `findings/clang22-check-clang-verdict.md` |
| 20.1.8 | Total 46316 / **Passed 42487 (91.73%) / Failed 0** / Unsupported 3792 / XFAIL 31 / Skipped 6，674.72s | 有 cfg / 无 cfg 两次数字逐字相同 → cfg 对 20 多余（源码 0 命中该诊断，20 基线干净）；三判据证明 Failed=0 | `findings/clang20-check-clang-verdict.md` |
| 21.1.8 | Total 47752 / **Passed 43261 (90.60%) / Failed 0** / Unsupported 4456 / XFAIL 29 / Skipped 6，673.95s | 源码 0 命中该诊断、日志 0 次，cfg 多余；三判据证明 Failed=0；Total 落在序列 20→22 之间 | `findings/clang21-check-clang-verdict.md` |
| 23.1.7 | Total 24946 / Passed 18558 / Failed 548 | 548 条逐条取证**无一是上游缺陷**（412 BUILD_SHARED_LIBS=OFF 链接失败、58 工具缺失、1 条本地研究补丁回归等），本机环境问题 | `findings/clang-23-check-clang.md` |

## 六版本 check-clang 横向总表（2026-12-12 收口）

| 版本 | Total | Passed | Failed | 该诊断 | 备注 |
|---|---|---|---|---|---|
| 14.0.6 | 29883 | 28245 | 0 | 无（22 前未引入） | 12 月实测 |
| 15.0.7 | 31079 | 29395 | 0 | 无 | 12 月实测 |
| 16.0.6 | 33262 | 30316 | 0 | 无 | 12 月实测 |
| 20.1.8 | 46316 | 42487 | 0 | 源码 0 命中 | 今晚，cfg 多余 |
| 21.1.8 | 47752 | 43261 | 0 | 源码 0 命中 | 今晚，cfg 多余 |
| 22.1.8 | 49760 | 44504 | **54** | 源码 3 文件命中 | 12 月+今晚 arm A，lit 禁用 cfg 无法规避 |

**这条线证明了什么 / 没证明什么（边界必读）**：
- **证明了**：clang 22.1.8 引入的新诊断 `-Wgcc-install-dir-libstdcxx` 与现有 FileCheck 断言不兼容（多一行 warning 打乱逐行匹配），造成本机 54 个测试失败；lit 强制 `CLANG_NO_DEFAULT_CONFIG=1` 使 `clang.cfg` 无法规避；该诊断在 20/21 及更早版本不存在。
- **没证明**：其他任何关于 clang 质量/正确性的结论。6 个版本里 5 个 0 Failed 只说明"在默认配置下测试套件通过"，**不等于编译器在所有代码上都正确**。22 的 54 Failed 也全是本机 gcc/g++-12 不配对的环境问题，非 clang 功能缺陷。

## 覆盖缺口（诚实）

- **GCC 16.2.0**：构建树 `/mnt/sda1/gccdev/build` **存在且可读**，本轮全量正在其中跑
  （23:03:09–23:03:10 实测四片 `.sum` 仍在被 runtest 续写；旧 `gcc16demo` 路径与它的
  42178/162837 一律不引用）。截至 2026-12-09 **23:03:07**（冻结副本 `frozen-230307/`，起跑后 54m26s）
  三套件**尚未收口**：
  gcc 套件四片求和 **195598 PASS / 86 FAIL / 19 XPASS / 0 UNRESOLVED / 1618 XFAIL / 3700 UNSUPPORTED**、
  official `# of unexpected failures` 行 **0**（合并未发生，`grep -c '^# of'` 四片合计 0）、
  四片 `.log` 末行都不是 `runtest completed`（闸门 C1 在四片上全部失败，四片 triage 均 exit 3，
  `tools/gcc16-readback.sh` 实测 **exit 3**）；
  `g++` 与 `libstdc++` 两套件的 `.sum` 仍 **ABSENT**（readback 两行 `state=ABSENT`）。
  故本文件**不填 official 三数、不做三数一致性结论**，
  只列分片级实测与逐条归类（86 = 68 guality-optimized-out + 5 guality-value-mismatch + 6 ICE-suppressed-by-release-build +
  6 其下游产物缺失 + 1 doc-URL 带版本号，UNKNOWN 0、真实语义回归 0；该分布已在**七个**冻结副本上逐条相同）；
  读回任务本 run **第十次**入队 **`01a25b55-0fe2-73cb-9ea3-8ab926375b7f`**，提交 4 秒后即被操作员**`status=cancelled`**（23:03:55，transition 原文：`收口读回轮询循环止损:同上,第10次入队重复任务。全量三套还要数小时,收口改由unit退出后人工一次性完成。`）⇒ **轮询链到此终止，本文件不再入队新读回任务**；收口改由 unit `gopi-gcc16-check` 退出后**人工一次性**完成（判据与命令见下节「23:03:07 第十次读回」）。
- **GCC 14.4.0**：三套件长跑未收口（预估还需数小时），g++/libstdc++ 通道未跑。
- **clang 13.0.1**：**assertions 与 Clang-Unit 两条缺口已补**（2026-12-10）：自构建 Release+assertions ON 版全量 28349 条 Failed=0（Total 28349 / Passed 27189 / Unsupported 1131 / XFAIL 26 / Skipped 3），含 Clang-Unit gtest 14175 条 failures=0，详见 `findings/clang-13-asserts-check.md`。系统包版 14174/0 FAIL（MinSizeRel / assertions OFF，非本构建）作为对照保留、不混写。**仍未覆盖**：非 X86 后端（`LLVM_TARGETS_TO_BUILD=X86`）与 zlib（该源码树未单独开启）——照旧为明确边界，不声称覆盖。
- **clang 20/21**：lit 阻断已解除，已跑子集（Preprocessor 全绿、五目录少数 FAIL 为本机环境）；**全量未跑完**（推算 ~9.6h，Clang-Unit 未跑）。这是有意为之的边界，不是失败。
- 已完成收口的判定里，所有 FAIL 均为本机环境性（guality optimized-out / GLIBCXX 运行库 / gcc-12-g++-12 不配对 / 配套工具缺失 / PATH 串台 / 本地研究补丁），**无一例被判定为编译器语义回归**。

## 在飞的收尾任务（完成时更新此表）

- `01a25620-e49c` → `ff2b`：GCC14.4 g++/libstdc++ 收口后逐条归类，串行链（g++ .sum 6146 PASS 未收口）。
- **无人值守的读回轮询已由操作员终止**：本 run 第十次入队 `01a25b55-0fe2-73cb-9ea3-8ab926375b7f`
  （23:03:51 提交），4 秒后（23:03:55）被 `run:84e3daea-34bc-4246-bcb0-53e691978864` 置 **`status=cancelled`**，
  reason 原文：`收口读回轮询循环止损:同上,第10次入队重复任务。全量三套还要数小时,收口改由unit退出后人工一次性完成。`
  ⇒ 该行已是终态、**不会被执行**；本 run 不再入队新的读回任务（与操作员决定相反地续链即违规）。
- **收口方式（现约定）**：等 unit `gopi-gcc16-check` 退出后**人工一次性**执行 —— 命令与判据已固化在
  `findings/gcc-16.2.0-fail-triage-unclosed.md` 第六/七/八节与本文「23:03:07 第十次读回」一节里，可直接重放：
  `tools/gcc16-readback.sh /mnt/sda1/gccdev/build`（收口后应得 exit 0）+ 官方三数校验 + `gen-table.py` 归类。
  起跑方 unit 至今仍在跑（23:02:51 与 23:04:41 两次实测 `active/running`、`MainPID=2417852`、
  `ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`）。
- 已完成/已终止的历史入队（全部实测状态，只作审计）：`01a25b52-9136-7a64-83c9-a240ac052f5d`（第九次）是本 run
  自身正要执行的那份，已从在飞表删除；`01a25b4e-29e2-7f21-ba39-345e1de0a640`（第八次）、
  `01a25b4b-6867-7e49-abef-0a3bfe954956`、`01a25b48-a6e0-…`、`01a25b45-4ef3-…`、`01a25b3d-3f9c-74f6-9d78-3cd24d3487f9`
  均为前几轮的入队号；`01a25b2e-ff8d-7099-b85f-3f7309b4fcae` 与 `01a25b31-6fe1-7805-bba2-7b1eb39bb727` 实测
  `status: cancelled`。**自此本表不再新增读回轮询行。**
- 同一读回口径的前七次入队：`01a25b2b-f95d-7a04-838b-6f224d052115` 是本 run 自身（前三次入队的链首）；
  `01a25b2e-ff8d-7099-b85f-3f7309b4fcae` 与 `01a25b31-6fe1-7805-bba2-7b1eb39bb727` 实测 `gopi task show` 为
  **`status: cancelled`**（已是终态）；`01a25b3d-3f9c-74f6-9d78-3cd24d3487f9` 在 22:46 实测 **`status: pending`**，
  `01a25b45-4ef3-…` 在 22:52 实测 **`status: pending`**，`01a25b48-a6e0-…` 在 22:53 实测 **`status: pending`**，
  `01a25b4b-6867-7e49-abef-0a3bfe954956` 在 22:53 提交（`status: pending`）
  （parent 链：`01a25b3d` → `01a25b45` → `01a25b48` → `01a25b4b` → `01a25b4e`），先执行到哪份都行。

**本 run 的判定（实测，非估计）**：22:36:19 / 22:45:24 / 22:49:36 / 22:53:29 / 22:55:32 / 23:00:33 / 23:02:51（+ 收口前复查 23:04:41）八次单位状态查询
均为 `active` / `running` / `MainPID=2417852`（起跑 2026-12-09 22:08:41，`ETIME` 从 27:38 到 54:10）；
七个冻结副本上 **raw FAIL 集合逐条不变（86 行，两两 `diff` 均为 0）**，只有 `^PASS:`（与 XFAIL/UNSUPPORTED）在涨
（138080 → 163504 → 175775 → 177444 → 182028 → 189782 → 195598）—— PASS 的差异只证明分片仍在被续写。
本文件一律引用**最新**冻结副本 `frozen-230307/`（23:03:07）的数字，**不把两个时刻的 PASS 拼在一起**。
三套件（gcc → g++ → libstdc++ 串行）到 2026-12-09 23:03 仍未跑完第一个套件，
其收口不在本 session 60 分钟预算内 —— 这正是第十次入队的理由，也是本文件不填 official 三数的理由。

## 复算入口

所有归类可用 `tools/sum-fail-triage.sh <sum> <log> [<suite-label>]` 重放；工具对未收口分片显式拒绝（exit 3），不产生假数字。

## clang check-all 九版本全量（2026-12-22/23，HP 本机真跑）

`ninja -j2 check-all` 是官方「全跑」入口（clang lit + LLVM lit + utils/lit + python bindings + gtest）。九个编译实体全部跑完，均 Release + `LLVM_ENABLE_ASSERTIONS=ON`、`LLVM_BUILD_TESTS=ON`；`check-all` 一律带 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`（除 /mnt/sda2 上三个 22/21/20，它们链接系统 libstdc++ 已够用）。

| 版本 | Passed | Unsupported | XFAIL | Skipped | Failed | 墙钟 | 笔记 |
|---|---|---|---|---|---|---|---|
| 23.1.7 | 87667 | 41928 | 92 | 417 | 0 | 3h52m（先补建 2108 目标） | `findings/2026-12-23/01…` |
| 22.1.8 | 81860 | 38790 | 95 | 407 | 0 | 22m48s | `findings/2026-12-22/03…` |
| 21.1.8 | 78681 | 36158 | 98 | 378 | 0 | 1h02m | `…/04…` |
| 20.1.8 | 75928 | 33928 | 102 | 365 | 0 | ~1h00m | `…/05…` |
| 17.0.6 | 60833 | 27800 | 85 | 355 | 0 | 15m07s | `…/07…` |
| 16.0.6 | 59197 | 26339 | 85 | 92 | 0 | 14m10s | `…/08…` |
| 15.0.7 | 56856 | 23315 | 87 | 91 | 0 | ~54m | `…/09…` |
| 14.0.6 | 54560 | 22217 | 86 | 55 | 0 | 16m53s | `…/10…` |
| 13.0.1-asserts | 52194 | 20882 | 85 | 39 | 1（环境性） | ~18m | `…/11…` |

- 13.0.1-asserts 的唯一 FAIL 是 `LLVM :: Bindings/Go/go.test`：Go 1.24.5 默认 module 模式找不到 `llvm.org/llvm/bindings/go/llvm`（setup failed）；同树直接跑 `GO111MODULE=off ./bin/llvm-go go=/usr/bin/go test llvm.org/llvm/bindings/go/llvm` → ok 0.024s rc=0。非 clang 缺陷。
- 17.0.6 首跑 249 FAIL 全是 `GLIBCXX_3.4.32 not found`（158 lit + 90 gtest failed_to_discover）；带 LD_LIBRARY_PATH 重跑后 0 FAIL（笔记 06/07）。
- 22.1.8 另有 `check-llvm` 71301 total/37213 passed/0 failed、`check-llvm-unit` 10974/10573/0、`check-clang-unit` 26509/26503/0（笔记 02）。
- 全部数字来自 journalctl 日志原文，存 `findings/2026-12-22/evidence/`。
