# 跑 GCC DejaGnu 三套件：入口、单用例冒烟、脱离 session 的执行链

日期：2026-12-08 · 任务 `01a251c5-702c-79f0-a3c7-abf211422f25`（GCC 14.4.0 DejaGnu 补齐）
前置：`findings/gcc-15.3.0-dejagnu.md`（15.3.0 三套件实测与 FAIL 定性判据）

> 这份文档只回答一件事：**在一棵已经 `make` 完成、但从未跑过 check 的 GCC 构建树上，
> 怎么把三套件启动起来，并且不浪费一次 6 小时的跑**。
> 它不含 14.4.0 的结果数字（结果在 `findings/gcc-14.4.0-dejagnu.md`）。

---

## 1. 三条入口的准确名字

构建树根 `/mnt/sda1/gccdev/gccs-build/14.4.0/Makefile` 实测存在以下目标（`grep -n '^目标:' Makefile`）：

| 要跑的东西 | 正确目标 | 说明 |
|---|---|---|
| C 前端 + 中后端 | `make -j4 check-gcc-c` | 实测 `make -n` 展开到 `--tool gcc` |
| C++ 前端 | `make -j4 check-gcc-c++` | 实测展开到 `--tool g++` |
| libstdc++ | `make -j4 check-target-libstdc++-v3` | 目标是 `check-target-` 前缀 |

**四个坑**：

1. `check-c` / `check-c++` 是**别名**，`check-c++` 会顺带跑 `check-target-libitm-c++` 与
   `check-target-libgomp-c++`（`Makefile:17613` 的依赖行），**不只是 C++ 前端**。要精确控制
   跑哪一套，用 `check-gcc-c` / `check-gcc-c++` 而不是 `check-c++`。
2. 顶层的 `check` 会跑 `check-lto` 等更多东西 —— 这正是不允许 `make check` 的原因。
3. **构建树里一开始根本没有 `gcc/testsuite/`**（14.4.0 实测 `No such file or directory`）：
   testsuite 目录、`site.exp`、`Makefile` 都是 **check 目标自己生成**的副作用，不是 `make` 的产物。
   所以"没有 testsuite 目录"不等于"不能 check"。
4. `make -n <check 目标>` **不是**安全的探针：它把整棵顶层 make 的宏展开（几万字符的环境变量
   dump）打到 stdout，`head` 会截断、管道会让退出码失真。想确认目标存在，`grep -n '^目标:' Makefile` 更直接。

---

## 2. 单用例冒烟（Launcher 之前的必做一步）

全量三套件在 8 核上约 6 小时（15.3.0 实测 22759 秒）。**在投 6 小时之前，先花 1 分钟证明
check 机制本身是通的**——否则一个 `site.exp` 路径错误会在 40 分钟后才暴露。

做法：用一个**临时的 TESTSUITEDIR**，只跑一个用例，产物不污染正式的 `.sum`：

```bash
cd /mnt/sda1/gccdev/gccs-build/14.4.0
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/gccs-install/14.4.0/lib64:/mnt/sda1/gccdev/gccs-install/14.4.0/lib

# C 前端
make -C gcc check-c RUNTESTFLAGS="dg.exp=20000108-1.c" TESTSUITEDIR=testsuite-smoke
# C++ 前端
make -C gcc check-c++ RUNTESTFLAGS="dg.exp=20090107-1.C" TESTSUITEDIR=testsuite-smoke2
```

14.4.0 实测输出（这是"机制通"的判据，两个数字都要在）：

```
# of expected passes		2
/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/xgcc  version 14.4.0 (GCC)     ← 版本行必须是 14.4.0
```

```
# of expected passes		8
/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/xg++  version 14.4.0 (GCC)     ← 注意是 xg++ 不是 xgcc
```

版本行是**这一步真正的价值**：它证明 runtest 用的是构建树里的 `xgcc`，而不是 PATH 里
系统那个 gcc 11。C++ 侧尤其要看 `xg++`。

冒烟完把 `testsuite-smoke*` 目录删掉（它们是临时目录，留着会被误认成结果）。

---

## 3. 半截 `.sum` 是本流程唯一的"假结果"来源

`.sum` 是**流式追加**的：runtest 边跑边写，被 kill 时文件里已经有内容，而且**可能已经含
`# of expected passes` 行**——只是那个数字对应的是"跑过的那一小部分"。

实测踩到（14.4.0，本轮）：给 libstdc++ 的 check 加了 115 秒 `timeout` 做探活，
结果 `libstdc++.sum` 里留下 `# of expected passes 58`，看起来像一份正常结果，实际是
全量约 2 万个用例里的 58 个。

**判据**（2026-12-09 纠正 —— 旧版这里写错了，见下方「为什么旧判据是错的」）：
四条全部满足才算收口，脚本化实现在 §3.2。

1. **C1** `.log` 最后一行匹配 `^runtest completed at ` —— runtest 正常退出的唯一硬标记。
2. **C2** `.sum` 与 `.log` 都含 `=== <tool> Summary ===` 头行，且 `.sum` 至少一行 `^# of`。
3. **C3** `.sum` 里 `^Test run by` 恰好 1 行（>1 = 同一份文件被重启追加，不是单次全量）；
   且 `.sum` 所在目录及其一级子目录下**不存在 mtime 晚于 `.sum` 的 `*.sum.sep`**。
4. **C4** `.sum` 的 mtime 在相隔 ≥10 秒的两次 `stat` 中不变（证明没有进程还在写）。若 mtime
   本来就比 10 秒更旧（历史结果），单次 `stat` 即为等价证据，不必空等。

被截断的 `.sum` 在 C1 就先挂掉：`.log` 里没有 `runtest completed at`。

### 3.1 为什么旧判据是错的（零计数行整行省略）

旧版写的是「看 `# of unexpected failures` —— 只有 runtest 真正跑完才会写这一行，写到它才是
完整结果」。**这条是错的**，它把零失败的结果永久判成未收口。

DejaGnu 的 `/usr/share/dejagnu/framework.exp`（`runtest --version` → `DejaGnu version 1.6.2`），
`proc log_summary` 起于 `:391`，输出循环在 `:448-464`：

```tcl
448  foreach x { PASS FAIL XPASS XFAIL KPASS KFAIL UNRESOLVED UNTESTED UNSUPPORTED } {
449      set val $test_counts($x,$which)
450      if { $val > 0 } { … clone_output "$mess\t$val" }
```

`if { $val > 0 }` ⇒ **计数为 0 的类别整行不写**。所以 `# of unexpected failures` 只在 FAIL
非零时出现，`.sum` 缺这一行 ≠ 未收口。实测（14.4.0 libstdc++，2026-12-09 04:32 收口）：
已收口、`# of` 只有 3 行（expected passes 19562 / expected failures 127 / unsupported tests 385），
`grep -c '^FAIL'` = 0 —— 一份完美的零回归结果，旧判据会永远判它未收口。

同理 `# of unexpected successes` 只在 XPASS 非零时出现（同机 4 份 `.sum` 对照：XPASS=0 的两份
`libstdc++.sum` 都无该行，XPASS=17 的两份 `gcc.sum` 都有）。**行跟着计数走**，这是可自证的等价实测。

**`.sum.sep` 存在本身也不是未收口证据** —— 这条比上面那条更容易踩。`contrib/dg-extract-results.sh`
合并成功后，分片文件作为**残留**留在盘上：实测 14.4.0 与 15.3.0 的 `gcc.sum` / `libstdc++.sum`
收口后都仍各有 4 个 `*.sum.sep`（libstdc++ 是 `normal1..normal4/`，gcc/g++ 是 `gcc1..3`、`g++1..3`），
且每个 `*.sum.sep` 自己也带 1 行 `Test run by` 和完整的 `# of` 块 —— 用「有没有分片目录」判收口
会把**已经收口**的结果判成未收口。判据必须用 **mtime 排序**：只有「分片比 `.sum` 新」才说明
合并还没发生（14.4.0 实测收口态：`libstdc++.sum` mtime 04:32:17 > `normal1/libstdc++.sum.sep`
04:32:16，分片更旧 = 合并已完成）。

**处置**：任何被人工超时打断的 check，必须**删掉它产生的 `.sum`/`.log`** 再重跑，
否则下一轮读文件的人会把半截数字当全量。

### 3.2 把判据脚本化

`tools/sum-fail-triage.sh` 把 C1-C4 实现成前置闸门：收口 → 正常出表 exit 0；未收口 → exit 3
并在 stderr 逐条打印挂掉的是哪一条判据。`ALLOW_PARTIAL=1` 保留为逃生门（只取 CATEGORY，
行号禁止引用）。它自己的回归自测：

```bash
tools/sum-fail-triage.sh --self-test     # 6 个用例，约 11 秒
```

用例覆盖：真实零 FAIL 已收口件必 exit 0（旧判据必挂的那个假阴性）、截断件必 exit 3、
分片比 `.sum` 新必 exit 3、**分片比 `.sum` 旧（合并残留）不得误判 exit 0**、
直接传 `*.sum.sep` 必 exit 3、最小合成件必 exit 0。

---

## 4. 脱离 session 的执行链

单 session 预算 60 分钟装不下 6 小时的 check。`job` 类型随 session 死，
`bash` 前台调用有 120 秒无输出安全网并 kill 整个进程组 —— 两者都不行。

用 `systemd-run --user`：unit 独立于登录会话，session 结束后继续推进。

```bash
systemd-run --user --unit=gopi-gcc14-check --collect \
  --setenv=HOME=/home/nick \
  /bin/bash /path/to/chain.sh
```

链脚本要点（本仓实测版本在 `$EVIDENCE/wrk/gcc14-check.sh`）：

- **串行**三套件，不是并行：`-j4` 是每个 make 内部的并行度，再叠三层并行会撞 14 GB 内存
  （`-j6` 曾 OOM）。
- 每套件跑完写一行 `.meta`：`suite= rc= secs= sum= sum_bytes= summary_line= closed=`。
  两个字段语义不同，别混：
  - `summary_line` = `.sum` 里 `# of unexpected failures` 那一行**是否出现**（0/1）。它问的是
    **「FAIL 计数是否非零」**，不是「是否收口」—— `if { $val > 0 }` 让零 FAIL 的已收口 `.sum`
    永远没有这一行（§3.1）。所以 `summary_line=0` **不能**读成「未收口 / 该重跑」。
  - `closed` = 按 §3 的 C1-C4 四条判据得出的收口标记（1=已收口）。**该不该回填只看这一个字段。**
    链脚本里最省事的写法就是直接调用本仓库的闸门，别自己重写一套：
    `if tools/sum-fail-triage.sh "$sum" "${sum%.sum}.log" >/dev/null 2>&1; then closed=1; else closed=0; fi`

验收 unit 状态的三个命令：

```bash
systemctl --user is-active gopi-gcc14-check        # active / inactive
systemctl --user show -p ActiveState -p SubState --value gopi-gcc14-check
cat $EVIDENCE/wrk/chain.log                        # 每套件一行
```

`.meta` 里 `closed=1` + `.sum` 存在，才算该套件**跑到并收口**，可以回填。
`closed=0` 意味着 unit 被打断或还在写（stderr 会指出挂在哪条判据）—— 该重跑，不要回填数字。
`summary_line=0` 只是说「这份结果零 FAIL」，与收口无关：14.4.0 libstdc++ 实测就是
`summary_line=0 closed=1`（旧链脚本把 has_done 写进 summary_line，于是这份完美结果在 `.meta` 里
看起来像没跑完 —— 这正是本次要修的第二个假阴性）。

新字段在 14.4.0 三份结果上的实测（2026-12-09，改后逐份跑一遍）：

| `.sum` | `summary_line` | `closed` | 读法 |
|---|---|---|---|
| `gcc/testsuite/gcc/gcc.sum` | 1（91 FAIL） | 1 | 有 FAIL 也有收口行，正常 |
| `gcc/testsuite/g++/g++.sum` | 1（1 FAIL） | 1 | 同上 |
| `x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum` | **0**（FAIL=0） | **1** | ← 旧判据在这一格撒谎 |
| 半截截断件（`head -400` 的 libstdc++） | 0 | **0** | 真未收口，C1 挂掉 |

两列**不是**同一个问题：`summary_line` 回答「有没有 FAIL」，`closed` 回答「跑完没有」。
遇到 `0 / 1` 这一格，唯一正确结论是「零回归，已收口，可以回填」。

### 4.1 起跑后的速率实测（判断"这一轮能不能等到"的唯一依据）

不要猜"大概几小时"，**每 2 分钟数一次 `.sum` 里的 `PASS:` 行，算实测速率**：

```bash
S=/mnt/sda1/gccdev/gccs-build/14.4.0/gcc/testsuite
a=$(grep -c '^PASS:' $S/gcc/gcc.sum); t0=$(date +%s); sleep 110
b=$(grep -c '^PASS:' $S/gcc/gcc.sum); t1=$(date +%s)
echo "rate $(( (b-a)*60/(t1-t0) )) PASS/min"
```

14.4.0 实测（`-j4`，2026-12-08 21:41–21:43）：1457 → 3156 PASS / 110 秒 = **926 PASS/min**，
0 FAIL。对照 15.3.0 的 gcc.sum PASS 量级（17 万+），**单 C 套件就要约 3 小时**，
三套件合计约 6 小时 —— 与 15.3.0 实测的 22759 秒（6h19m）互相印证。

结论：**60 分钟 session 内不可能等到 summary 行**。起跑后立刻收工是正确决策，
不是偷懒；把 `wrk/*.meta` 交给下一轮回填。

### 4.2 unit 的生命周期边界

`systemd-run --user` 起的 unit 属于 **user manager**（`app.slice`），不是 session scope：
session 结束不会带走它。但它依赖 user manager 本身——`loginctl show-user <u> -p Linger`
为 `no` 时，**该用户最后一个 session 退出则 user manager 停止、unit 一并被杀**。
在有常驻图形会话的机器上这不是问题；纯 SSH 机器上必须先 `loginctl enable-linger`（需 root）。

---

## 5. 判定沿用 15.3.0 已实测判据（不要重新发明）

| 现象 | 判定 | 取证动作 |
|---|---|---|
| `gcc.dg/guality/*` FAIL，`-O0/-O1` 全无 | 环境性 `GDB` 调试信息质量 | 按优化级别分布统计，`-O0/-O1`=0 FAIL 即定性 |
| `.sum` 里 `Excess errors:` **为空** + 只有 `exit status is 1` | 并行超时，不是语义错误 | `.log` 搜 `WARNING: program timed out`；再**串行单用例重跑** |

`.log` 动辄 40 MB 以上：**不要全文 grep**，先 `grep -n` 关键告警，再 `sed -n 'N,Mp'` 取窗口。
