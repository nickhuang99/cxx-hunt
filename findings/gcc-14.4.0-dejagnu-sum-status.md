<!-- doc-class: normative -->
# GCC 14.4.0 DejaGnu 三套件 .sum 收口状态（2026-12-08 22:19 实测）

**采集时刻**：`2026-12-08T22:19:13+08:00`（本 run，session `01a255da-644f-75c6-90aa-4cec778fd338`）
**判定**：**三套件均未收口。** 1 份 .sum 存在但是**半截分片文件**（无汇总行，不得引用），2 份 .sum **根本不存在**。
**不存在「跑完了但没读到」的可能**：unit 实测仍 `active (running)`，4 个 runtest 进程正在跑**第 1 条**套件。

本文件全部数字都是本轮 `systemctl` / `stat` / `grep` / `pgrep` 的实测输出，无外推冒充。外推部分一律显式标注「推算」。

---

## 一、unit 状态（实测）

```
$ systemctl --user is-active gopi-gcc14-check
active

$ systemctl --user show gopi-gcc14-check -p ActiveState,SubState,MainPID,ExecMainStartTimestamp,CPUUsageNSec,MemoryCurrent,NRestarts,Result
ActiveState=active
SubState=running
MainPID=3935118
ExecMainStartTimestamp=Tue 2026-12-08 21:39:06 CST
CPUUsageNSec=8501732112000
MemoryCurrent=486395904
NRestarts=0
Result=success
```

- 已运行：`ps -o etime= -p 3935118` → **40 分 06 秒**（21:39:06 起，采集于 22:19:13）。
- `NRestarts=0` —— 没有重启过，进度是连续的。
- unit 主体是 `/bin/bash /home/nick/.gopi/sessions/01a251c5-702c-79f0-a3c7-abf211422f25/wrk/gcc14-check.sh`（transient service，`/run/user/1000/systemd/transient/`）。

## 二、三份 .sum 逐一实测

| # | 套件 | 绝对路径 | 状态 |
|---|---|---|---|
| 1 | `check-gcc-c` | `/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/gcc/gcc.sum` | **EXISTS 但半截**：2802360 字节，mtime `22:18:40`，`# of unexpected failures` **0 行** |
| 2 | `check-gcc-c++` | `/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite/g++/g++.sum` | **ABSENT**，且父目录 `gcc/testsuite/g++` **不存在** |
| 3 | `check-target-libstdc++-v3` | `/mnt/sda1/gccdev/gccs-build/14.4.0/x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum` | **ABSENT**，父目录存在但无 `libstdc++.*` 任何文件 |

实测命令与输出（原文）：

```
$ for p in gcc/testsuite/gcc/gcc.sum gcc/testsuite/g++/g++.sum \
           x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum; do
    if [ -f "$p" ]; then echo "$p EXISTS $(stat -c 'bytes=%s mtime=%y' $p) summaryline=$(grep -c '# of unexpected failures' $p)";
    else echo "$p ABSENT"; fi; done

gcc/testsuite/gcc/gcc.sum EXISTS bytes=2802360 mtime=2026-12-08 22:18:40.019752777 +0800 summaryline=0
gcc/testsuite/g++/g++.sum ABSENT
x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum ABSENT

$ ls -d gcc/testsuite/g++
ls: cannot access 'gcc/testsuite/g++': No such file or directory
```

### 2.1 为什么第 1 份 .sum 不能引用（关键）

`gcc/testsuite/gcc/gcc.sum` 现在是**四个 runtest 分片文件之一**，不是合并后的全量结果。三条独立证据：

1. **`gcc/Makefile:4435-4447` 的 `-j` 并行分支**：`check-gcc` 在 `$(filter -j%, $(MFLAGS))` 为真时，先跑 `check-parallel-gcc` + `check-parallel-gcc_{1..128}`（本机实测 `ps -o args= -p 3935489` 里有 **129 个** `check-parallel-gcc*` goal），跑完后才用 `contrib/dg-extract-results.sh` 把各分片 `gcc.sum` 重命名为 `gcc.sum.sep` 再合并回 `gcc/testsuite/gcc/gcc.sum`。
2. **合并步骤尚未发生**：`ls gcc/testsuite/gcc/*.sep` → 无输出（合并前一定先有 `.sum.sep`）；分片协调目录 `gcc/testsuite/gcc-parallel/` **仍存在**（`gcc/Makefile:4459` 的 `rm -rf $(TESTSUITEDIR)/$*-parallel` 在合并成功后执行）。实测该目录内有 **1680 个计数标记文件**（`lib/gcc-defs.exp` 的 `gcc_parallel_test_run_p` 每 10 个 testcase 建一个文件做批次分配）。
3. **四个分片各有独立的 `Test run by` 头行**，四份都在增长：

```
gcc : Test run by nick on Tue Dec  8 21:39:09 2026
gcc1: Test run by nick on Tue Dec  8 21:39:09 2026
gcc2: Test run by nick on Tue Dec  8 21:39:09 2026
gcc3: Test run by nick on Tue Dec  8 21:39:09 2026
```

四份分片实测（同一时刻 `22:18:40` 快照）：

| 分片 | 字节 | PASS | FAIL | 已完成 .exp |
|---|---|---|---|---|
| `gcc/testsuite/gcc/gcc.sum` | 2802360 | 34486 | 35 | 44 |
| `gcc/testsuite/gcc1/gcc.sum` | 2545763 | 31030 | 6 | 44 |
| `gcc/testsuite/gcc2/gcc.sum` | 2669897 | 32951 | 47 | 44 |
| `gcc/testsuite/gcc3/gcc.sum` | 2542336 | 31366 | 3 | 44 |

**结论：拿 34486 这个数字当 check-gcc-c 的结果就是错的** —— 它是 4 个分片之一，合并后才是全量。

## 三、实时计数与进度（实测）

采集于 `22:19:13`，四份分片合计：

```
PASS=130464   FAIL=91   XFAIL=1159   UNSUPPORTED=1476   XPASS=17
```

- **正在跑的套件**：`ps` 显示 4 个 `expect -- /usr/share/dejagnu/runtest.exp --tool gcc`，**`--tool gcc` 只有一个值**（`sort -u` 后仅 `gcc`）——即当前只有 C 套件，g++ 与 libstdc++ 的 runtest 一个都没起。
- **已完成 .exp**：union distinct = **44**；分母取 GCC 15.3.0 同套件已收口的实测全集 = **180**（`grep '^Running ' .../15.3.0/gcc/testsuite/gcc/gcc.sum | 去重 | wc -l`）。
- **进度不能只看 .exp 计数**：44 个里有 `gcc.dg/torture/dg-torture.exp` 这种巨型项（15.3.0 里它单独贡献 **25471 PASS**）。两种口径并列给出：
  - .exp 计数口径：`44/180 = 24.4%`
  - PASS 总量口径：`130464/209377 = 62.3%`
  - `gcc.*` 择一口径（与 15.3.0 的 183841 可比）：`110101/183841 = 59.9%`
- 四个分片当前都停在 `gcc.dg/torture/dg-torture.exp`（共识式批次分配，四进程抢同一批 testcase 属正常）。

## 四、速率与 ETA（实测速率 + 显式标注的推算）

**实测速率**（两次采样，本 run job 内运行 120 秒）：

```
P1_total=128301 P1_gccdot=107938
P2_total=130306 P2_gccdot=109943
dt=120s
rate_total_per_min=1002   rate_gccdot_per_min=1002
```

即 **1002 PASS/min（4 分片合计）**，与此前 briefing 记的 926 PASS/min 同一量级（略高，因为现在进入 torture 这种纯编译型 .exp 段）。

**推算（不是实测，按当前速率线性外推，不含速率下降风险）**：

| 项 | 剩余 PASS | 推算耗时 |
|---|---|---|
| 套件 1 `check-gcc-c` 余量 | 209377 − 130464 = 78913 | ≈ **79 min** |
| 套件 2 `check-gcc-c++` 全量 | 243589 | ≈ **243 min** |
| 套件 3 `check-target-libstdc++-v3` 全量 | 20153 | ≈ **20 min** |
| **合计** | — | ≈ **342 min ≈ 5.7 h** |

**互相印证（实测，非推算）**：GCC 15.3.0 同一构建机、同一 DejaGnu 三套件的实际耗时（由各 `.sum` 的 `Test run by` 首行与文件 mtime 相减）：

| 套件 | 起 | 止（mtime） | 实测耗时 |
|---|---|---|---|
| `gcc.sum` | 2026-12-07 07:00:55 | 2026-12-07 13:54:18 | **413 min** |
| `g++.sum` | 2026-12-07 17:42:12 | 2026-12-07 21:55:13 | **253 min** |
| `libstdc++.sum` | 2026-12-07 21:55:13 | 2026-12-08 00:00:46 | **126 min** |

15.3.0 合计 792 min（那是 `-j6` 全量 `make -k check`，含三套件串行）；14.4.0 是 `-j4` 且只串行三套件 → 5.7 h 的推算与 792 min 的实测同量级，方向一致。**无论如何都远超 60 分钟 session 预算。**

## 五、两份缺失 .sum 的缺失原因（证据链，不是猜测）

串行链脚本 `wrk/gcc14-check.sh` 的结构决定了「第 1 条没跑完，第 2、3 条的命令行从未执行」。实测证据：

1. **脚本是 `set -u` + 顺序 `run`**：`run gcc` → `run gpp` → `run libstdc++`，每个 `run` 都阻塞等上一条 `make` 返回。
2. **`wrk/` 里只有 `gcc.out`，没有 `gpp.out` / `libstdc++.out`**：
   ```
   $ ls -l wrk/*.out
   -rw-rw-r-- 1 nick nick 46723 Dec  8 22:15 .../wrk/gcc.out
   ```
   而 `run()` 的第一件事就是 `"$@" > "$E/wrk/$name.out"` —— 第 2 条命令若被 shell 展开，`gpp.out` 必然被创建。它不存在 ⇒ 那条命令从未开始。
3. **没有任何 `.meta`**：`run()` 每次返回才写 `$name.meta`。`wrk/` 下只有 `launch.meta`（上游链写的启动元数据），`gcc.meta` / `gpp.meta` / `libstdc++.meta` 全无。
4. **`chain.log` 只有一行**：
   ```
   cleaned 2026-12-08T21:39:06+08:00
   ```
   `run()` 返回后会 `cat $name.meta >> chain.log`；日志里没有 `suite=gcc ...` 行 ⇒ 第 1 条套件本身都还没结束。
5. **进程证据**：`pgrep -c -x expect` = 4，`ps ... | sed 's/.*--tool //' | sort -u` = `gcc`。**没有一个 `--tool g++` 的 runtest 存在。**
6. **目录证据（为何 `g++/` 目录都不存在）**：GCC 的 `check-*` 目标是**创建** testsuite 目录（`gcc/Makefile:4468-4469` 的 `test -d $(TESTSUITEDIR)/$(check_p_subdir) || mkdir ...`）。`make -j4 check-gcc-c++` 走到 `gcc` 子目录建 `testsuite/g++` 这一步时，链条还卡在 `check-gcc-c`。所以 `gcc/testsuite/g++` 不存在 = **那条命令没启动过**，不是「跑了但产物被删」。
7. **libstdc++ 目录的 mtime 是决定性证据**：
   ```
   $ stat -c '%n mtime=%y' x86_64-pc-linux-gnu/libstdc++-v3/testsuite
   x86_64-pc-linux-gnu/libstdc++-v3/testsuite mtime=2026-12-08 21:39:06.762668167 +0800
   ```
   这个 mtime 正好是 `chain.sh` 第 22-24 行 `rm -f .../libstdc++.sum .../libstdc++.log` 的删除时刻，**此后该目录再未被写入**（现在 `22:19`，13 分钟后仍是 21:39:06）。目录里 `grep -i 'libstdc++\.'` 无任何匹配。⇒ 该套件从未启动，不是产物丢失。

## 六、链的 chain.log / .meta 现状（实测）

```
$ ls /home/nick/.gopi/sessions/01a251c5-702c-79f0-a3c7-abf211422f25/wrk/
chain.log  chain.start  cxx-smoke-c.log  cxx-smoke-cxx.log
gcc.out  gcc14-check.sh  launch.meta  smoke-c-gcc.sum  smoke-cxx-g++.sum

$ cat chain.log
cleaned 2026-12-08T21:39:06+08:00

$ cat chain.start
start 2026-12-08T21:39:06+08:00 pid=3935118
```

预期在链走完后出现的 `gcc.meta` / `gpp.meta` / `libstdc++.meta` **均不存在**，`chain.log` 里应有的三行 `suite=...` 摘要**一行都没有**。

## 七、必须记录的风险：`Linger=no`

```
$ loginctl show-user nick -p Linger
Linger=no
```

该 unit 是 `systemd --user` transient service，挂在 `user@1000.service/app.slice/`。
`Linger=no` 意味着：**nick 的最后一个 login session 退出时，user manager 会被停止，unit 连同 4 个 runtest 进程一并被 SIGKILL**，6 小时的进度归零。

- 当前 `State=active`、`loginctl list-sessions` 有 5 个 session，所以现在还活着。
- 处置选项（不在本 run 权限内）：`loginctl enable-linger nick`，或保持至少一个 session 常驻。
- 这是**本机配置缺陷**，不是本次测试的问题；但它会在无人值守时把三套件腰斩。

## 八、本 run 的结论

| 收口判据 | 结果 |
|---|---|
| `gcc.sum` 存在且含 `# of unexpected failures` | ✗ 存在但是分片半截文件，**0 行汇总** |
| `g++.sum` 存在且含汇总行 | ✗ 文件不存在，父目录都不存在 |
| `libstdc++.sum` 存在且含汇总行 | ✗ 文件不存在，目录自 21:39:06 起未被写过 |
| unit 已跑完 | ✗ `active (running)`，`--tool gcc` 阶段，40 分钟 / 推算 5.7 h |

**三套件均未收口，原因全部是「链仍停在套件 1」**，而非产物丢失或路径错位。
**本 session（60 分钟）内不可能看到任何一份汇总行** —— 剩余推算 342 分钟。

### 下一步（供后续任务，不在本任务范围）

1. **不要 kill、不要重跑**：链仍在正常推进，`NRestarts=0`、CPU 持续消耗、四个 `.sum` 的 mtime 每秒更新。
2. 下一轮探活只看两个判据：`chain.log` 是否出现 `suite=gcc rc=0 ... summary_line=1`，以及 `gcc/testsuite/gcc/*.sum.sep` 是否已生成（`.sep` 出现 = 合并已开始）。
3. 三份 .sum 都收口后，FAIL 的类别归属由兄弟任务 `01a255da-646b-76e0-a9ad-72d3af6de31e` 负责，落 `findings/gcc-14.4.0-dejagnu.md`。
4. 建议在上游链里补 `loginctl enable-linger` 或确认有常驻 session，否则长时间链随时可能被腰斩。

---

**本轮实测数据备份**：`/home/nick/.gopi/sessions/01a255da-644f-75c6-90aa-4cec778fd338/evidence-snapshot.txt`

---

## 附录：报告落盘后的复核（同一 run，`22:20:06`）

写完本文件后立即再测一次，确认结论未变、unit 未中断：

```
$ systemctl --user is-active gopi-gcc14-check
active

gcc/testsuite/gcc/gcc.sum        EXISTS 2850425B mtime=2026-12-08 22:20:06.115641448 +0800 summary=0
gcc/testsuite/g++/g++.sum        ABSENT
x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum  ABSENT

live: PASS=131830  FAIL=91  已完成 .exp=44  union  exp=176 行（含 4×44 分片重复）  runtest 进程=4
```

与正文 `22:19:13` 快照相比：`gcc.sum` 从 2802360 → 2850425 字节，PASS 从 130464 → 131830（约 +1000/min，与实测速率一致），**sum 仍无汇总行，另两份仍不存在**。结论稳定。
