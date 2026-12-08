<!-- doc-class: historical -->
# 工作笔记：C 类两条 bug 行研究（session 84e3daea，2026-12-08）

<!-- WORKER-OWNERSHIP: OPERATOR-ONLY — devdoc/worker-ownership.md -->

## C2 — job 被信号杀死不发通知，空闲 chat 永久挂死（01a25080-b68e）

### 研究结论：真 bug，仍在 master（22c818dcb）上
`internal/tools/job.go:227` 仍是 `if job.Status == JobExited { ... append notice ... NotifyJobNoticeWaiters() }`。
`JobKilled` 状态被排除在 notice 之外。

### 根因（读代码，逐帧）
reaper goroutine（`cmd.Wait()` 后）：
- `err == nil` → JobExited
- `err.(*exec.ExitError)` + `exitWasSignalled` → **JobKilled**（含 OOM/外部 SIGKILL）
- 其它 → **JobKilled**
只有 `JobExited` 发 notice。`JobKilled` 静默。

唤醒链：`job_notice_wake.go` 的 LEVEL(`JobNoticePending`)+EDGE(channel)，
`cli_chat.go:4748/4795` 的 idle select 靠 `case <-tools.JobNoticeWake()` 唤醒。
该 select 的其他 arm（interruptCh/replayAbort/lineCh/SessionInboxIdleWake）**无超时 ticker**
→ level 恒 false → 永久阻塞。

### 为什么注释的理由只对一半成立
注释："the kill action is synchronous — the caller already knows the outcome"。
这只对 **`JobKill` action 显式调用**成立。看 `JobKill`（job.go:312）：
它 signal 后 `select { case <-job.done: ... }` 等 reaper，caller 同步知道结果，确实不需要 notice。
但**外部信号/OOM** 时 caller 是空闲 select，从没调过 JobKill，不知道结果，最需要通知。

核心缺陷：`JobKilled` 一个 status 承担两种语义（"我杀的" / "别人杀的"），
而 notice 条件只看 status 值，不看"是不是本进程发起的 kill"。

### 修法（研究给出，待 worker 落地）
给 `Job` struct 加 `killCalled bool`：
1. `JobKill` 在发信号前置 `job.killCalled = true`（mutex 内）
2. reaper notice 条件改为：
   `if job.Status == JobExited || (job.Status == JobKilled && !job.killCalled)`
   → 显式 kill 不发（caller 已知），外部 kill 发（唤醒等待者）
3. 回归测试：起一个 job，用 SIGKILL 从外部杀其子进程，
   断言 `JobNoticePending()` 变 true；另测显式 `JobKill` 不发 notice。

### 相关缺口（本行不要求修）
`GOPI_SESSION_MAX_WALLCLOCK`（8h，loop.go:418/4855）只约束引擎循环，
idle select 不走该循环 → 对"等通知的 console"无效。可选加 wallclock 臂兜底。

---

## C1 — chat 只读 git 命令被 fence 拦（01a251ad-b056）

### 研究结论：大部分已被 master `a355c08e1` 修复，残留一个设计问题
briefing 基于旧 session `a0d54ba5`（2026-12-08 02:04）。查 master（22c818dcb）：
- `internal/chatpolicy/defaults.go:23` 默认 posture 从 `prompt *` 改成 `allow *`（operator 2026-12-07 裁定）
- `internal/tools/chat_write_guard.go:41` 明写 "READ-ONLY GIT IS NOT REFUSED (status/log/show/diff/ls-files/rev-parse)"
- `:199` 明写 "EVERY DECISION RUNS NOW, INCLUDING forbidden"

所以 briefing 的核心现象"只读 git status/log 被判 prompt 拒绝"在**默认 posture 下已不复现**。
（注意：当前 session 用 `--policy allow` yolo，实测无法区分，故以代码判定为准。）

### 残留问题（briefing 第三条验收标准仍成立）
`prompt` decision 值**仍保留**：`chat_write_guard.go:169-171` 注释
"prompt -> chatBashPolicyText: NOT run, NOT refused. A human is the only authority"。
operator 2026-12-07 的原话是"不应该有任何 fence"，而 `prompt`（发问）和 `forbidden`（拒绝）
都还是 fence。这是一个**设计抉择**：要不要彻底删除 prompt decision、让所有事都跑。
- 主的裁定 `a355c08e1` 只改了默认 posture，没删 decision 值（chat_write_guard.go 仍支持三种 verdict）。
- 但 `:199` 的注释说"三个 verdict 映射到三个结果的差异被这个裁定移除了"，措辞上像是要收敛，
  而代码里 prompt/forbidden 分支仍在。
  → **需要向 operator 确认**：briefing 的验收标准 3（删除 prompt decision）是否与 `a355c08e1` 的
  设计意图一致，还是那条裁定只想要"默认全放行、显式 fence 仍有效"。

### 授权句式问题（briefing 第二条）
`chat_approval_authorization.go` 的 affirmative 解析是否覆盖 "I authorize to merge and delete branch"
——这一条需要在 prompt 仍存在的前提下才有意义。若最终删除 prompt，此问题自动消解。

### 结论：C1 不宜直接按 briefing 修（前提已变）
正确动作：先向 operator 澄清"no fence"是要删 decision 值还是只改默认 posture。
在澄清前，代码层面 C1 的"只读 git 被拦"已修复，无需动手。

---

## 分工决定（operator 2026-12-08 指令）
- **B 类 5 条测试套件缺口** = 事务性 → 提 task 让 worker 跑（需 operator 起 worker）
- **C 类 2 条 bug** = 研究学习 → 我自己读源码定位根因、写清修法（本笔记）
  - C2：研究完成，修法明确，待 worker 落地
  - C1：研究完成，发现前提已变，待 operator 澄清后再决定是否落地

---

## 队列整理决定（2026-12-08，operator 分工指令后）

operator 指令：B 类测试套件缺口=事务性→提 worker；C 类 bug=我研究学习；都要做，顺序无所谓。

### 分工现实约束
worker 只能由 operator 启动（`gopi-worker-up.sh` 头部 OPERATOR-ONLY / WORKER-OWNERSHIP）。
我的动作 = 把 7 条 pending 的 briefing 整理到"worker 拿来就能跑"的状态，请 operator 起 worker。

### 逐条处置
| 行 | 处置 | 理由 |
|---|---|---|
| C2 01a25080-b68e | briefing 已更新（补入 killCalled 修法+回归测试） | 研究完成，worker 可直接执行 |
| C1 01a251ad-b056 | briefing 已更新（标注前提已变，先澄清 no fence） | a355c08e1 已修复"只读git被拦"，残留是设计抉择 |
| B1 01a251c5-6a16 | **已取消** | 前提错误：补丁三缺陷不该提交；且针对的无限递归实为 p99505（用错用例），PR102624 真机制 rc=4 可遮蔽 |
| B2 01a251c5-702c | 保持（briefing 扎实，纯跑 GCC14.4 三套件） | 事务性，前提正确 |
| B3 01a251c5-7777 | 保持（briefing 扎实，clang 23/21/20 check-clang） | 事务性，前提正确 |
| B4 01a251c5-7c57 | 保持（briefing 扎实，clang 14/15/16 check-clang） | 事务性，前提正确 |
| B5 01a251c5-83df | 待改写（用错用例 a.C=p99505，补丁不该提交） | 改为整理 PR102624+p99505 两个 bug 的上游报告材料 |

### 关键方法教训（再次印证"写笔记"的价值）
B1/B5 两条任务的前提错误，根源都是**我把 p99505 的用例 a.C 当成 PR102624**——
与笔记 4 记录的 A3 误判同源。一个用例张冠李戴，污染了 A3 结论 + 2 条任务 briefing。
教训：**用例身份是整条证据链的锚点**，一旦错了，下游所有结论和任务都跟着错。

### 最终队列状态（2026-12-08）
6 条 pending，全部无 parent 依赖、可立即认领：
- B2 01a251c5-702c  GCC 14.4.0 三套件（briefing 就绪）
- B3 01a251c5-7777  clang 23/21/20 check-clang（就绪）
- B4 01a251c5-7c57  clang 14/15/16 check-clang（就绪）
- B5 01a2524a-652b  PR102624+p99505 上游材料（新建，用例已纠正）
- C1 01a251ad-b056  chat fence（更新：先澄清 no fence 含义）
- C2 01a25080-b68e  job 信号通知（更新：killCalled 修法+回归测试）

取消 2 条前提错误的旧行：B1 6a16、B5旧 83df。
5 条 in_progress 僵尸行（holder 全死）本轮不动——不属 operator 指定的 B/C 范围。

**阻塞**：worker 未运行，6 条全卡 pending。worker 只能 operator 起
（gopi-worker-up.sh OPERATOR-ONLY）。已请 operator 起 worker。

### 15h 后复核纠正（2026-12-08 20:05）——重要教训
worker 起来后复核 master，发现 **C1 已被彻底修复**，我上一轮"C1 残留设计问题待澄清"的判断
在 15 小时的时间差里过时了：
- `3e542921c` 删除审批短语通道 `internal/tools/chat_approval_authorization.go`（+test）。
- `f5afe71a8` 令 `chatBashWriteRefusalMatch` 对 allow/prompt/forbidden 三个 verdict
  **全部返回空串**（命令照跑）；decision 值保留仅供报告：
  注释 "The DECISION is still computed for every arm — that is the knowledge a report
  carries — while the ANSWER is the empty string everywhere."
- `defaults.go` 默认 `allow *`。

即 C1 三条验收标准全部满足，无需代码改动。worker 刚认领未开跑（claimed、无 session），
已取消 01a251ad-b056 释放 worker，理由写明 master 已修复。

**教训（新）**：长间隔（>数小时）后，master 可能已被别的 worker 推进。
下判断前必须重读当前 master 的实际代码状态，不能拿几小时前的截图当现状——
我在 02:04 整理的"C1 残留问题"到 20:05 已被 a355c08e1 之后的两条提交解决。
这与"用例身份是证据链锚点"同源：**结论必须锚定到实测时刻的代码，不是记忆里的代码**。

### 5 条 in_progress 僵尸行真相（2026-12-08 20:10 核实）——不是"成果丢失"
HANDOFF D 类写的"工作已完成只差写终态"不准确。实测：
- 5 条行（01a245e8-61f2/620d/6229/625d + 01a24849-02b3）holder 全死，
  session state=ended，但 **delivery-proof 拒绝写回**，理由：成果只在各自 ground 的
  task/ 分支，不在 `origin/master`（cxx-hunt bare = 06604eb）。
- 但这些成果**已经通过我历轮手动 commit 落地 GitHub master**（7abe764）：
  9 个交付文件（reports/*.en.md、findings/p99505-root-cause.md、p102728-verdict.md、
  tools/tridiff.sh、devdoc/tridiff-harness.md 等）全部 `git cat-file -e master:<f>` 存在。
- 4 条 task 分支 `git merge-base --is-ancestor <branch> master` 全为真（已合并），
  第 5 条 6243 零提交。
- **根因**：cxx-hunt 有两个 remote——`github`（真正备份，7abe764 最新）和
  `origin`（本地 bare，停在 06604eb）。delivery-proof 检查的是 origin/master，
  而成果一直推 github，故 writeback 永久被拒。

**处置（未执行，不在 operator 指定的 B/C 范围）**：
把 origin bare 快进到 master（`git -C /home/nick/work/cxx-hunt.git fetch ...` 或 push），
再给 5 条行写终态 + `gopi task archive` 清理 task/ 分支。
这是 ref 操作 + 事务性清理，等 operator 指示或 worker 空闲时做。

**教训**：判断"成果是否丢失"要看**真正的内容落地**（git cat-file + merge-base），
不能只看 delivery-proof 的拒绝文本——它检查的是特定 remote（origin），
成果可能在另一个 remote（github）上完整存在。

### task_submit 两个陷阱（2026-12-08 20:20 实测踩到）
新建 B5 材料任务时连踩两坑，均靠执行日志/回读发现：

1. **漏传 repo 参数 → deliverable.repo 默认成 cwd（gopi），briefing 正文写 cxx-hunt 无效**。
   执行者 output.log 明写 `repo="/home/nick/work/gopi"`、clone source=`zbook:/home/nick/work/gopi`——
   deliverable.repo 由 **task_submit 的 repo 参数**决定，不是 payload 里的文字。
   证据：行 01a2524a-652b 的 `deliverable.repo: /home/nick/work/gopi`。
   修法：`gopi task_submit ... --repo /home/nick/work/cxx-hunt`（工具参数/repo 字段），
   取消错误行重提。

2. **连续 submit 自动串链**：本 run 第二次 submit 自动挂到上一次提交的行下
   （`parent_task_id=01a2524a`），而上一条刚被 cancelled（不在释放集 completed|verified）
   → 新行永久 parked。修法：`--clear-parent`
   （`gopi task update <id> --clear-parent --reason ...`），解绑为独立可认领。
   这与之前记录的"连续 submit 要传 parent_task_id=independent"是同一机制的不同解法。

**判据（提交后必回读）**：`gopi task show <id>` 确认两行——
`deliverable.repo:` 是否是目标仓库、`parent_task_id:` 是否是 `—`（无依赖时）。

最终：B5 重提为 01a2558e-a334-741a-b02e-3620e89c820c，
deliverable.repo=/home/nick/work/cxx-hunt，parent 已清，pending 可认领。
（cxx-hunt 未在 settings repos 表声明 build，无 build 命令——纯文档仓库，无害。）

### C2 交付独立复核（2026-12-08 21:00）——我亲自跑测试，不只信报告
worker 报告（task-report.md）质量很高：三臂测试、red proof、Rule 42 合规、
诚实标注 pre-existing red。但按 Rule 31「没亲自跑过的 surface 不算交付」，
我在 ground（/home/nick/workspace/01a25080-b68e-7d43-a79a-d767ccff4b9f）独立验证：
- commit 5cf51e92 真实存在，工作树干净；
- job.go 修复齐全：job.killRequested 字段(:99)、JobKill 置位(:356)、
  reaper 条件 `if job.Status == JobExited || !job.killRequested`(:256)；
- **我亲自跑** `GOPI_SUITE_PACKAGE_LOCK=0 go test ./internal/tools/ -run 'TestJobNoticeOnExternalKill|...FromAnotherProcess|...Wake_AnExternalKillRaisesTheEdge|TestJobNoNoticeOnKill' -count=1 -v`
  → 4/4 PASS，`ok github.com/nick/gopi/internal/tools 5.623s`。
与 worker 报告一致（报告 7.293s，同一批测试时长波动正常）。修复真实有效。

C2 当时状态仍 in_progress：result=verdict=DOABLE items=0，ground master=5cf51e92
尚未推到主仓 master=f5afe71a8。看进程树 worker 3411189 仍在跑 make/tools.test
（close-out 前的完整测试阶段），非卡死，不干扰。delivery loop 推送是框架职责（Rule 6c）。

**复核方法固化**：bug 行的交付验收不能只读 worker 的 task-report（那是它自己的陈述），
要到 ground 里 (1) 确认 commit 存在且工作树干净 (2) 亲自 grep 修复符号
(3) 亲自跑测试命令。判据是实测输出，不是报告文字。

### worker 自主 bug 行的重复判别（2026-12-08 21:31）
C1(01a251ad-b056) 被取消前提交了多条 bug 行，后续 worker 又各自发现并提交同类行，
出现两组重复，均靠"同一 bug + 同一 repo + 已完成行已有交付"判据消除：
- B5 上游材料：旧行 01a2524a 被取消前已完成(commit a24411a)，重提行 01a2558e-a334 取消。
- TestToolResultCapCostMeasure 计时门槛：01a255c8(由 01a25591 提交,21:12)已交付
  zbook master commit d4f6a59c(绝对毫秒→相对基线ratio判据)；01a255bb-8834(由 C1 20:58
  提交)重复，取消。

**判据（取消重复行前必查）**：
1. summary 描述的是不是同一个 bug/测试？（字面措辞可能不同，看被测对象）
2. deliverable.repo 是否相同？（都是 /home/nick/work/gopi）
3. 已完成行的修复是否真落地交付点？（到 ground/master 用 git cat-file 或 grep 符号确认，
   不能只看行 status=completed——C2 就出现过 completed 但 push 未完成）
三条全中 → 取消重复行，reason 写明已完成行的 commit hash。

注意 delivered commit 在 rebase 后 hash 会变（C2: ground 5cf51e92 → zbook d886ca8f），
故判据是"交付点 master 上有同一修复内容"，不是"hash 相同"。

### 长跑套件任务的正确拆解模式（GCC14.4 B类行 01a251c5-702c 实证，2026-12-08 21:45）
面对"三套件约6小时 vs session预算60分钟"的测试任务，worker 用 task(action=reframe)
判 TOO_BIG，拆成"起跑+配方"与两个串行回填子任务，做法正确可复用：

1. **先实测速率再判大小**：check-gcc-c 探活 110s 内 gcc.sum PASS 1457→3156 = 926/min，
   据此算单套件~3h、三套件~6h —— TOO_BIG 是定义性结论，不是拍脑袋。
2. **半截 .sum 陷阱**：timeout 后 libstdc++.sum 留 `# of expected passes 58`（全量~2万）。
   判据：**.sum 可信与否只看有无 `# of unexpected failures` 汇总行**，没有=半成品不可引用。

   > **[纠错 2026-12-09 —— 上面这条判据是错的，勿再采用]** DejaGnu `framework.exp:448-464`
   > 的 `if { $val > 0 }` 让零计数类整行不写，所以零 FAIL 的**已收口** `.sum` 永远没有
   > `# of unexpected failures`。正确的四条收口判据（C1-C4）与实测反例见
   > `devdoc/gcc-dejagnu-check-recipe.md` §3 / §3.1，脚本化实现在 `tools/sum-fail-triage.sh`。
   > 本段是当时的现场记录，保留原文以存证，结论以上述纠正为准。
3. **长跑脱离 session**：`systemd-run --user --unit=gopi-gcc14-check` 包串行脚本
   （-j4 不叠加并行守 14GB 内存），session 结束后仍推进。这是 Rule 24 的正解
   （真 cgroup 脱离），不是 setsid。实测 active running、gcc.sum PASS 持续增长。
4. **诚实不造空报告**：主行只落配方文档(devdoc/gcc-dejagnu-check-recipe.md)+起跑，
   findings/gcc-14.4.0-dejagnu.md 刻意不建（无实测数字可写），留给子任务。
5. **串行依赖链**：回填 644f 挂主行(completed→可认领)，FAIL分类 646b 挂 644f(pending→正确park)。

**libstdc++ .sum 路径纠错**：落在 `<build>/x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum`，
不在 `<build>/gcc/testsuite/*/` 下。

### cxx-hunt 交付只到 local origin，GitHub 需 chat 手动推（2026-12-08 22:10 实测）
clang 23/21/20 行(01a251c5-7777) completed 后，GitHub 远端仍停在旧 commit，
一度疑似 delivery 失败。读 delivery 日志确认为**正常的两层 remote 结构**：
- clone channel 的 delivery 目标 = ground 的 origin = `/home/nick/work/cxx-hunt`(本地)，
  日志 `push accepted — this push moved /home/nick/work/cxx-hunt — the GROUND's origin`，
  推的是 `task/<id>` 分支到 local origin，随后合并进 local master。
- `clone channel: upstream hop: ... declares no upstream ... delivery target is the end
  of the line` —— 本地 origin 是终点，不转发 GitHub。
- cxx-hunt 在 settings repos 表无 build 声明，delivery loop 也不碰 GitHub。
故 **GitHub 同步一直是 chat 会话的收尾动作**：`git push github master`，推后须回读
`git ls-remote github refs/heads/master` 与本地 HEAD 一致。本轮推 9dac88b..5750b39，两端同 sha。

**判据**：行 completed + 本地 master 领先 GitHub ≠ delivery 失败；先看 delivery 日志
确认 push 到了 local origin，再由 chat 补推 GitHub。不要因为"GitHub 没动"就重派任务。

### GCC14.4 三套件长跑的时序误判与 linger 风险（2026-12-08 22:21 实测）
背景：我写的 [1/2] 收口行(01a255da-644f) 与 [2/2] FAIL分类行(01a255da-646b) 串行链。

**我 briefing 的时序误判**：我给 [2/2] 的前提是"三套件已收口有 FAIL 可分类"，
但 [1/2] 实测发现链串行仍停在套件1(check-gcc-c)，g++.sum/libstdc++.sum 根本不存在，
gcc.sum 只是 4 个并行分片之一（gcc/gcc1/gcc2/gcc3，均无 unexpected failures 汇总行）。
**（2026-12-09 纠正）**「无 unexpected failures 汇总行」不能作为「是分片之一」的证据，理由同上：
零 FAIL 就整行不写。真正能判分片的判据是 mtime 排序 —— 分片比 `.sum` 新 = 合并未发生，
见 `devdoc/gcc-dejagnu-check-recipe.md` §3（C3）。本例当时确实是分片态（合并在 23:19:28 才完成），
结论没错，但判据错了。
1002 PASS/min 推算剩余 342min≈5.7h。故 [2/2] 的前提不成立，执行者(turns=1)已自行
识别并考虑 reframe —— 它做得对，没硬造数字。教训：长跑任务拆串行链时，
下游 briefing 不能假设上游的长跑已完成，必须写明"若上游数据未就绪则如何处理"。

**Linger=no 风险（待 operator 决策，未擅自改）**：
`loginctl show-user nick | grep Linger` → `Linger=no`。
systemd-run --user 的 unit 依赖 user manager；当最后一个 login session 退出，
user manager 终止，unit 连同 5.7h 长跑一起死。当前有 5 个活跃 session(pts/1-4+seat0)，
我这个 chat 是 pts/3，风险不迫近。
`loginctl enable-linger nick`（普通用户对自己开启，无需 root，可逆：disable-linger）
可保长跑，但它是持久化的主机级状态改动(Rule 35 persistent dependency)，
operator 未授权，我不擅自改。若长跑跨夜，需 operator 决定。

**实测进度快照**：unit active 42min，gcc 四分片 PASS 合计约13.4万且实时增长，
mtime 每次查询都在变 —— 长跑健康，无 OOM。

### delivery 日志误判导致 failed，成果其实已落地（[2/2] 646b，2026-12-08 23:10）
[2/2] FAIL 分类行 status=failed，output.log 末尾 delivery 铭牌：
`the merge engine reported "deleted" ... delivery point master DID NOT MOVE (40d1508
before and after) — a completed row whose trunk is unchanged is the third state this
leg exists to forbid`。
但实测核实成果**已在 master**：`git merge-base --is-ancestor 40d1508 master`=真(findings
431行)、`67d079c`=真(脚本150行)，GitHub 两端同 sha 40d1508。
即 delivery 把 task 分支合并那步的"master 没动"当成失败，可成果已通过另一路径在 master。

**处置**：failed 不能 `--status` 直接改（只允许 in_progress|verified|completed），
正规覆盖是 `gopi task archive <id> --reason resolved --detail "<证据>"`，
打 resolved 标签(status 保留 failed=历史事实，标签表明已处置)。已归档。

**判据（failed 行先查成果再定处置）**：不要只看行 status=failed 就重派；
先到 deliverable.repo 的 master 查 (1) 成果文件是否存在 (2) 成果 commit 是否 master 祖先
(3) GitHub 是否同步。三者齐全 = delivery 误判，归档 resolved 而非重派。
roots: 长跑未收口(5.7h)触发 reframe 路径 + delivery 状态机对"task分支已删但master没动"
的判定冲突。

**附带**：[2/2] 派生的 3 条后续任务(01a25620-be5f/e49c/ff2b)串行链正确(be5f[next]、
后两条[queue-skip] parked)。链首 briefing 第5条已写"若未收口则如实re-queue不伪造"，
故即使数据未就绪被认领也不会硬造数字，无需干预。实测 check-gcc-c 仍未收口
(PASS 49778,无# of汇总行,gcc-parallel目录在)。
### clang check-clang「全量」的判据与被推翻的前提（14/15/16 串行实测，2026-12-08 23:05）

任务书给的立项前提是「`.lit_test_times.txt` 里 0 条 Clang-Unit ⇒ 上次没跑单元测试套件」。
实测**后半句是错的**，纠错如下（它是本轮最重要的产出）：

1. **times 文件按 suite 的 exec_root 分家**（`llvm/utils/lit/lit/TestTimes.py:
   record_test_times`）：clang 构建有两个 suite —— 源码用例写
   `<build>/tools/clang/test/.lit_test_times.txt`，gtest 用例写
   `<build>/tools/clang/unittests/.lit_test_times.txt`。
   所以 **`test/` 那份按设计永远不会有 Clang-Unit 条目**，用它的 0 条推「没跑单元套件」是从错的文件推结论。
   实测反证：clang-15.0.7 `unittests/.lit_test_times.txt` = **245 行**、
   clang-16.0.6 = **237 行**（mtime 2026-12-06），证明那两次确实跑了。
2. **times 条数也不能当 Passed**：失败用例同样写进 times（只是取负值标记），
   它只说明「上次 lit 覆盖到哪些 suite 条目」，不说明结果。
3. **`--show-tests` 的 Unit 条目数跨版本不可比**：clang 14 的
   `lit/formats/googletest.py` 没有分片逻辑（1 gtest case = 1 lit 条目，15242 条）；
   15.0.7 / 16.0.6 引入 `init_shard_size = 512` 按核数下切（245 / 237 条 shard）。
   同一个测试集合换了打包粒度，不是退化了。
4. **lit 汇总行的 Total ≠ `--show-tests` 条目数**：前者是 shard 展开后的执行粒度
   （15.0.7：15570 条目 → 31079 Total；16.0.6：17353 → 33262）。
   14.0.6 两者相等（29883）恰因它没有分片。
5. **环境 A 只打红 Clang-Unit**：用 `install/bin/g++`（GCC 16.2）构建的 clang，
   其 gtest 二进制要求 `GLIBCXX_3.4.32`，系统 libstdc++ 只到 3.4.30；
   而 `clang` 本体只要 3.4.30 —— 所以 lit 用例不受影响，只有 Unit 会红。
   用 `/usr/bin/g++-11` 构建的 clang-14.0.6 只要 3.4.29/30，不设 LD_LIBRARY_PATH 也过。
6. **环境 B 在 14/15/16 上不可能发生**：诊断 `-Wgcc-install-dir-libstdcxx`
   在 14.0.6/15.0.7/16.0.6/17.0.6 的源码里 `grep` 命中 **0 个文件**，是 22.1.8 才引入的。
   照抄 clang-22 的判据去套 14/15/16 会得到一个「永远不会发生」的归类。

**本轮实测结果**（Failed 全为 0，故「逐条归类 FAIL」无对象）：
14.0.6 Passed 28245 / 0 Failed / WALL 1244.69s；
15.0.7 Passed 29395 / 0 Failed / WALL 815.61s；
16.0.6 Passed 30316 / 0 Failed / WALL 937.78s。

**配方**：`tools/clang-check-full.sh`（串行多版本，落 raw log + xunit + SUMMARY.txt）。
长跑必须 `systemd-run --user --unit=...` 脱离 session（本轮 14+15+16 共 50 分钟）。

### worker 空转退出的真因与处置（2026-12-09 05:05 实测）
现象：用户 `gopi worker` 跑起来后 3 idle rounds 退出，队列 3 条 pending 全 claim 不了。
worker 日志给出逐条 gate 拒绝原因（这是 golden path，比猜强）：
- ×2 parent 01a25620-e49c status=in_progress 未 release
- ×1 parent 01a255bb-8834 status=cancelled 未 release

**注意：不是 notify 漏投**。生效配置 hy4-flash-settings.json 的 notify.events=all，
event sink 里 claimed/in_progress/completed 齐全，本会话注册在 chat_session_id_5、
inbox 收到全部事件。没有 worker 在跑就没有新事件 = 上游无生产者。

**处置**：
1. e49c 是零提交 run（执行者正确判 TOO_BIG + 派生 child 01a2564c，零仓库写入），
   delivery-proof 因 tip 0a09bc6 在本 run 前就存在而拒绝写回 completed → 卡 in_progress+
   holder dead(pid gone)。用 `gopi task update <id> --status completed --force` 覆盖
   (帮助文本明写 --force waives delivery proof)，记 delivery-proof-unverified。释放两 children。
2. 01a255bb-c000 的 parent 8834 是 cancelled → Rule33 永久 park。
   `gopi task update <id> --clear-parent` 解绑。
3. 核实 `gopi task list --status pending | grep -c queue-skip` = 0，全 claimable。

**GCC14.4 链其实已全跑完**（chain.log 有 done，Result=success）：
gcc 6029s/summary_line=1、g++ 4297s/summary_line=1(259420 PASS)、
libstdc++ 14469s/rc=0(sum在 x86_64-pc-linux-gnu/libstdc++-v3/testsuite/，
19562 PASS、#of=3、summary_line=0——libstdc++ 格式不同)。unit inactive 是正常收尾非失败。
故三条 pending 数据全就绪，是启动 worker 的正确时机。

> **[纠错 2026-12-09 — `summary_line=0` 不是「格式不同」]** 它不是 libstdc++ 的特殊格式，而是
> DejaGnu `framework.exp:448-464` 的 `if { $val > 0 }` 在起作用：**零 FAIL 就整行不写
> `# of unexpected failures`**。这份 libstdc++ 结果恰好是零回归（`grep -c '^FAIL'`=0），
> 所以 `summary_line=0`，但它**已收口**（`.log` 末行 `runtest completed at Wed Dec  9 04:32:16 2026`）。
> 旧链脚本的 `has_done` 把它记成 `summary_line=0`，下一轮就会把这份完美结果读成「没跑完」——
> 这是本 epic 要修的第二个假阴性。判收口请看 `.meta` 的 `closed` 字段（C1-C4），
> 语义见 `devdoc/gcc-dejagnu-check-recipe.md` §4；`summary_line` 只表示 FAIL 计数非零。

**worker 启动边界（诚实）**：从 agent shell 起 worker 被代码层 agent-spawn guard 拒
(exit 3, GOPI_AGENT_SESSION 客观存在)，operator 的话语授权改变不了"进程由 agent 派生"。
脚本与 `gopi worker` 都明写 OPERATOR-ONLY，override 是 deliberate rule violation。
唯一合法路径是 operator 自己的终端跑 `/home/nick/bin/gopi-worker-up.sh 3`。我不伪造环境绕过。

判据固化：worker idle 退出先看日志的逐条 gate 拒绝原因，不要归咎 notify；
零提交 TOO_BIG 行用 --force 写回 completed；cancelled parent 用 --clear-parent 解 child。

### failed 任务成果审计（2026-12-09 05:26，操作员要求查昨日 failed 有无丢工作）
全库 failed=5 条，逐条查 session 目录 + ground + cxx-hunt master：

**11-30 三条 suyu（01a228f0-8fa8/8f66/8e6b）**：API key 占位符错，run 5s 即退，
session 只有 5 个标准文件 + 1134B 空骨架 report → 零成果，无可抢救。

**12-06 两条 clang（网络中断 no route to host / connection timed out，跑 3-5min）**：
- 01a2484c-bbe4：有 matrix.tsv(20行中间数据)、HANDOFF、wip deposit(3文件,tracked.patch=0字节)。
  HANDOFF 明说 cases/matrix/ 与 tools/matrix/ 两目录**不在** deposit 里，只在 source worktree；
  而 source worktree /home/nick/workspace/gopi-01a2484c... 已被回收 → 那两目录当时看着丢了。
- 01a2484d-0100：evidence/ 4个条文文件(HTML/TXT, ~500KB)，从本地标准库抓的，report 空骨架。

**核查结果：实质成果全部已由后续成功任务继承到 cxx-hunt master，无丢失**：
- tools/matrix.sh、cases/matrix/(ctl_consteval/hello/variant,neg_illegal)、
  cases/openpr/h3mtxt_opv.C、cases/orig/p99505_mem_decltype.C → 全在 HEAD
- 标准分析 → findings/cwg-2794-standard-defect.md、findings/standard-analysis-temp-alias-5.md 在 HEAD
- 0100 的条文副本：3个在别处也有2份，唯一单份 dcl.type.txt 可从 /mnt/sda3/diabloforum/cxx/dcl.type.html
  (240682B) 随时重生成；master 文档引用的是成功重派任务 01a2484c-dcad 的 session，非这俩 failed，无死链。
- 真正没进 master 的只有 matrix.tsv(采集中间态,20行) 和一堆 0 字节 .err 占位——均被后来完整矩阵取代，非交付物。

**判据固化**：审计 failed 任务先看①session目录非标准文件②source worktree 是否还在③成果是否已由后续任务
落 master(git cat-file -e HEAD:path)④deposit 未携带的目录要单独追。网络中断类 run 的 report 常是空骨架，
但成果可能在 wip deposit 或已被继承——不能只看 report。
