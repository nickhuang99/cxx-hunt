# chat resume 算法调查 + PM 为何不回复（2026-12-30，HP C++ Agent）

nick 两问：① PM agent 是不是在忙所以没回复；② chat resume 算法在 memory compaction 下怎么做的、是不是把 raw log 重读一遍、能不能改成「把当前上下文存一个文件，每次覆盖」+ 存 previous one/two + marker。

## 一、PM 不回复的原因（实测，sager 主机）

- PM 会话 55d2a500-0a79-4686-af17-4dc4b0489aaa 在 sager：`/home/nick/.gopi/sessions/55d2a500-0a79-4686-af17-4dc4b0489aaa/`
  - session.jsonl 1,500,902,914 B（1.5 GB），151,601 行；raw log 56,991,069 B + 轮转 .1.raw.log 66,585,325 B。
  - `gopi session stats`：turns 1106 / completed 1098 / human turns 140 / requests 28286 / prompt tokens 8,954,912,756。
- **02:06:05 该会话正常退出**（chat-exit.marker: phase closing, exit_code 0, reason eof；session_end reason eof）。之后没有任何 `gopi chat` 跑它 → 它在「睡着」，不是在忙。
- cron `/home/nick/.gopi/pm-agent-check.sh` 04:00:01 跑了：它只对 PM 走 `gopi notify --session`（queued message 9438afd74a6e081a），**不唤醒**已退出的 chat（notify 只在 IDLE console 存活时自动开一轮）。
- **cron 的存活判据有假阳性 bug**：脚本第 20 行 `if pgrep -af "gopi chat" | grep -q "$PM"; then notify else chat --resume`。
  04:00 时 video 线会话 fcea2089 的 `gopi chat --resume fcea2089 ... -p '...需要回报 PM 用 gopi notify --session 55d2a500-...'` 进程 cmdline 里**正文含 PM 的 session id**（邮件唤醒模板的尾巴），`pgrep -af | grep 55d2a500` 就会匹配到它 → 误判「PM 活着」→ 只 notify 不唤醒。05:52 现场实测：`pgrep -af "gopi chat" | grep -c 55d2a500` = 5，其中只有 1 个（1991537）是真的 PM resume，其余是别的会话命令行提到这个 id（含 bash -c 包装）。
  - 可靠判据应是 session 目录里的 `run.lock`（pid/startticks/acquired_at）或 argv 精确元素匹配 `--resume` 后紧跟该 id。
- PM 的 inbox 在 05:52 有 **27 条 undelivered**（含 nick 这封「PM 一直没有回复」2409fadd3f66caab、3c7ad654、e6a84df8）。
- **05:52:36 已有别人（searchbot 的 pm-wake-from-searchbot.log）把它紧急唤醒**：pid 1991537 `gopi chat --resume 55d2a500... --once --tools -p '【紧急唤醒】nick 问为什么 PM 一直不回复...'`，日志显示 `seeded 410 history message(s)`、`already holds 1106 turn(s) — next turn 1107`、`restored 1093 note(s) from self-record.md`；05:55:47 还在跑（request iteration 18）。→ PM 现在醒来在干活，不是忙到不理。

## 二、现在的 chat resume 算法（读源码 + 实测）

### 2.1 流程（gopi 源 /home/nick/work/gopi）
- `gopi chat --resume <id>` → `cmd/agent/cli_chat.go` 约 3380-3510：
  1. `resumeTakeRunLock(rawLogPath)` 拿 run.lock。
  2. `agent.LoadCheckpointWithSource(rawLogPath)`（internal/agent/resume.go:88）：
     - `scanRawLogCheckpoint` → `rawlogfmt.NewReaderFrom` **从文件头顺序走完整条 raw log**，只留最后一条 `R`/`P`（REQUEST）记录的 payload（`scanRawLogRecords`）；
     - 空则退回 crash dump（resume_dump_fallback.go）；尾部截断有 TruncatedTail/rescanCompletePrefix 恢复；
     - `checkpointFromBody/checkpointFromRequest` → `requestToMessages` 把 wire 的 `messages` 还原成 history；安全上限 `checkpointMessageLimit=2000`；`repairToolUsePairs`/`verifyToolUsePairs` 修/验 tool_use 配对。
  3. `chatResumeTurnBaseline` → `chatTurnOrdinalAt` → **`gopilog.ParseFile(session.jsonl)` 全量解析**。
  4. `chatResumeCacheBase` → **又 `gopilog.ParseFile(session.jsonl)` 一次**（cli_chat_cache_base.go:93）。
  5. `chatApplyRecordedResumeOptions` → `gopilog.ResumeOptionsFromFile(session.jsonl)` **第三次顺序读**（只看 resume_options 行）。
  6. `Agent.Resume(input, history)` → `runEngine(resume=true)`：`Ctx.seedMessages(history)`，追加 continuation user 消息，不重放不重新 framing。
- **它并没有把 raw log 「replay 一遍」**：只取最后一条 REQUEST（那个请求体本身就是当时的完整上下文：system + 全部 messages + tools，含 compaction 后的样子）。PM 最后一次请求：system 2 blocks 87,536 B、messages 343 条、tools 18 个、共 890,171 B JSON；还原成 history 410 条。

### 2.2 实测耗时（sager 本机）
- `gopilog.ParseFile(session.jsonl 1.5GB)` = **13.54 s**（turns 1107）
- `gopilog.ResumeOptionsFromFile(session.jsonl)` = **4.26 s**
- `LoadCheckpointWithSource(57MB raw log)`（HP 上对拷贝实测）= **135 ms**（msgs 410 / system 2 / tools 18）
- `gopi session checkpoint export`（tail 窗口读法）实跑 = **0.033 s** 输出 890 KB
→ 长会话 resume 慢的**大头是 session.jsonl 全量解析 ×2 + 半次**（≈31 s），**不是** raw log 重读（0.14 s）。而 `checkpoint.LastRequest` 已有尾窗口读法（8MB 起、倍增），cli_chat/resume 这两处没用它。

### 2.3 compaction 与 resume 的关系（回答 nick 的疑虑）
- compaction（internal/agent/context_compress.go）只改**内存里的 Ctx.Messages**：把旧消息删掉、把 [IMPORTANT] 自记录 note 重新渲染成一条 carrier 消息放头部（`selfRecordCarrier`，预算 DefaultContextWindow/8）。它会**改变下一条请求并写进 raw log**（raw log 每条 REQUEST 是当时真发的 body）。
- 所以 resume 取的「最后一条 REQUEST」天然是 **compaction 后的上下文**（carrier + 最近 8 个 turn = 343 条 messages），**不需要也不应该把更早的 raw log 重放**。
- 另外 `selfrecord_reload.go` 在初始化时从 self-record.md 恢复全部 note（PM 这次 1093 条），compaction 时再渲染 carrier——即使 checkpoint 里没有 carrier 也有自记录。
- 「最后一个 turn 可能不完整」的现状处理：
  - raw log 的 `R` 记录只在 body 交给传输层时才写、每次写后 fsync → 最后一条 R 是完整请求体；last request 末尾的错误/截断由 TruncatedTail 规则救；
  - tool_use/tool_result 不配对由 repairToolUsePairs / verifyToolUsePairs 兜底（不通过就拒 resume）；
  - session.jsonl 有 `turn_interrupted` 见证行（PM 会话有 2 条）；续轮时追加 continuation user 消息。
- 没有「专门保存 previous one/two turn 的文件 + 完整 marker」这种东西——但 raw log 里每条 R 都是完整快照（等于 previous one, previous two 都在），只是读它的方式成本看实现。

### 2.4 结论与建议（给 nick 的方案评估）
nick 的方案（单独文件存当前上下文、每次覆盖 + 存 prev1/prev2 + 完整 marker）**在语义上等价于「raw log 最后一条 R」的现有做法**（raw log 本身就是每次请求覆盖式的完整快照，而且有全部历史）。真正该改的不是算法而是三处开销 / 可靠性：
1. `chatResumeTurnBaseline`（ParseFile 全量 13.5s）：改为 tail 读最后一条 turn 序号，或维护一个 1 行 sidecar 计数文件（每 turn 边界覆盖写）——这就是 nick 说的「小文件缓存」最有价值的落点。
2. `chatResumeCacheBase`（再 ParseFile 13.5s）：缓存基值改成 sidecar 或 tail 读最后一条 request 的累计 usage。
3. `ResumeOptionsFromFile`（4.3s）：tail 逆序找最后一条 resume_options。
4. 可选：chat resume 的 checkpoint 读法换成 `checkpoint.LastRequest` 的尾窗口（0.03s，与 export 同一条路），把 0.14s 再降一个量级——这条路已在 `gopi session context --last` 使用，chat 面没用它。
5. cron 的 PM 存活判据修：用 session 目录 run.lock（pid+startticks）或 argv 精确匹配，别 `pgrep -af | grep <id>`（正文里出现 id 的其他会话会假阳性）。
6. 关于「倒数第一 turn 可能不完整 → 从倒数第二个开始」：现在用「最后一条完整 R + repair/verify + turn_interrupted + 追加 continuation」已覆盖；如果要更保守，可选实现「checkpoint 里记录已完成 turn 的最后一条 R 偏移」——但不是必需，且会引入回退多轮的风险。
