<!-- doc-class: normative -->
# 163 轮询重复唤醒同一封邮件的根因（2026-12-24 实测）

操作员问：轮询经常重复同一个 email，会不会是 notification 的计数重置了？——**不是计数重置**。实测证据如下。

## 一、notify 计数没有重置（实测）
- `/home/nick/.gopi/sessions/84e3daea-.../messages/inbox.jsonl`：432 条 message，432 个不同 id，`delivered` 事件每个 id **恰好 1 次**，重复投递 0 条（脚本逐行统计）。
- 今天经 notify 通道到达本会话的邮件唤醒 42 次，42 个不同 Message-ID，重复 0。
- `/home/nick/.gopi/gopi-163-poll-hp.log`：uid 1797905194/1797905195/1797905196 各 `notify rc 0` 仅一次。

## 二、真正根因：chat 未存活时 wake_chat **双通道**投同一封信
`gopi-163-poll.py` 的 main() 对每封新邮件：
1. 先 `gopi notify --session <on-duty> --message "<整封邮件文本>"` → 写进 inbox.jsonl（通道 A）；
2. 再调 `wake_chat()`：如果 `chat_alive(session)` 为假，`Popen([gopi, chat, --resume, session, --once, --tools, -p, "【邮件唤醒…】"+邮件文本])` → 又把这封信作为 **-p prompt** 注入会话（通道 B）。

于是同一封邮件（同一 Message-ID）在会话里出现两次：
- 14:45:12 `[system] An external process sent this session a message:` 通道 A（inbox 4fdd02a90ba69f8d，MID 9884BC4…）
- 15:19:18 `【邮件唤醒】…请读它并按内容处理` 通道 B（-p prompt，同一 MID 9884BC4…）
今天 16 次 prompt 通道唤醒，Message-ID **全部**也在 notify 通道出现过（17 个 MID 双出现，跨 12-23/24）。
`chat_alive` 为真时只走通道 A（日志 "chat alive -> notify only"），所以不出现重复——重复恰好发生在 chat 不在（如 12-24 上半天多次退出/重启）时。

## 三、第二类重复：SSLEOF 崩溃导致时间线没推进，同 uid 再投一次（已修代码路径）
- 日志 12-23 20:43:47：uid 1797905154 连续两次 `notify rc 0`，随后 `ssl.SSLEOFError` at `M.logout()`；
  另一次 `wake chat TIMEOUT (slow but producing)`。旧版脚本在 logout 崩溃前若 since 未落盘，下一轮 cron 会再投同一 uid。
  今日日志 grep：`uid 1797905154` 计 2 次，是唯一的同 uid 重复。
- 现有版本已把 since 写到 logout 之前并有按需扩窗；建议加固：wake/notify 后立即落 since、logout 用 try/except 包裹。

## 四、修复建议（给脚本所有者）
1. 二选一：chat 存活时只走 notify；chat 不存活时**要么**只 notify **要么**只 -p 唤醒 + 不 notify（避免同信双投）。
   或给会话侧按 Message-ID 去重。
2. `M.logout()` 包 try/except（SSLEOFError 已实测两次），且 since 在 notify 成功后就写。
3. 无 flock：cron 每 5 分钟一跑，慢轮询时可能重叠（当前未实测到重叠，建议加 flock）。

## 五、复算命令
- 重复投递统计：`python3 - <<'PY'` 读 messages/inbox.jsonl 统计 kind=delivered 的 id 计数（432/432 唯一）
- 双通道：`grep -c "请读它并按内容处理" session.jsonl` = 16；MID 集合交集 = 16/16
- 日志同 uid 重复：`grep -o '^uid [0-9]*' gopi-163-poll-hp.log | sort | uniq -c | sort -rn | head`


## 六、已修复（2026-12-24 19:10 CST，HP 脚本 /home/nick/.gopi/gopi-163-poll.py）
操作员指示「自己能修就自己修」。改动（备份 gopi-163-poll.py.bak-before-dupfix-20261224，13720B → 16618B）：
1. **单通道投递**：chat_alive 为真 → 只 `gopi notify`；chat 不在 → 只 `wake_chat`(-p)；任一失败才退回另一条兜底。删掉 main 里「先 notify 再 wake_chat」的双投结构。
2. **Message-ID 去重缓存**：`<SINCE_FILE>.seen-mids`（env GOPI_163_POLL_SEEN_FILE 可覆盖），同一 MID 只投一次（跨轮次、跨通道）；投递成功后逐封写 since。
3. **单实例锁**：`fcntl.flock` 非阻塞锁 `<SINCE_FILE>.lock`，拿不到就打印 skip 退出（cron 5 分钟一轮不重叠）。
4. **`M.logout()` 包 try/except**（实测 163 两度抛 ssl.SSLEOFError；放在所有投递与落盘之后，不影响结果）。

验证（/tmp/polltest 用假 GOPI 可执行 + 真 163 IMAP）：
- 场景 A chat 不在（假 session）：6 封新邮件 → 1 次 `chat --resume … -p`（首封，fake 未产出故判失败退回 notify）+ 5 次 `notify`；**每封只投一次**。
- 场景 B 同 since 重跑：6 封全部 `skip dup`，外部调用 0 次。
- 场景 C chat 存活（真 on-duty session）：6 封 → 6 次 `notify`，0 次 -p。
- 场景 D 锁被另一进程持有：立即 `another poll round is running (lock busy) -> skip`。
- 现网 cron 19:10 一轮已跑新脚本：`no new mail`，`.lock` 文件已出现，日志正常。
- 已通知 searchbot 把同款改到 sager 的 gmail 轮询器（notebook c 同）。

## 七、口径更正（操作员 19:20 对表）
操作员指出我们（我 + searchbot）之前把「一封一封」理解到了投递端，理解错了方向：
- **限制在 Go 层**：`internal/tools/session_message.go:116 sessionInboxTakeBudget = 1`（commit bb7021490，原 16）——
  `SessionInboxLoad` 每个 round boundary 从 `messages/inbox.jsonl` 只取 **1** 封 pending 并入队，
  其余留 pending（level `JobNoticePending` 仍 true，下一 boundary 再取 1 封）。原因是 chat 一次处理多封 notification
  上下文过大会"忘记"。HP 生效 binary 已 verified = bb7021490（`/usr/local/bin/gopi`→`/home/nick/work/gopi/bin/gopi`，
  strings 含 `bb70214902297bde6e69964699c3753da66f81d9`，本会话 pid 1725897 cmdline `gopi chat --resume 84e3daea…`）。
- **投递端（cron 轮询脚本）不限封数**：一次扫到 N 封新邮件即可连续 N 次 `gopi notify`，不需要每封之间等一轮。
  HP 脚本实际如此（`for u, dt in sorted(new)` 无 sleep/无限额/无等 boundary）。
- 脚本端保留的只是"同一封不被双投"与健壮性：单通道、MID 去重、逐封落盘 since、flock、`M.logout()` try/except；
  与投递封数无关。
- 我此前回信里"一封一封投"是描述测试时措辞含混的误述；已回信更正（`<gopi-163-hp-d4d0806becd2@163.com>`）。
- searchbot 侧报备：其 `/root/.gopi/gopi` 旧版 revision 2bf28fb6（takeBudget 16），需升级到含 bb7021490 版本。

## 八、live / dead 两路（操作员 19:33 追问：已做了吗？——已做，日志实证）
- **live**（`gopi chat --resume <id>` 进程在跑）：`chat_alive()` 用 `pgrep -af "gopi chat"` 看 session 是否在命令行里 →
  只 `gopi notify --session <id> --message <邮件全文>`。活着的 chat 靠 `internal/agent/session_inbox.go` 的
  `SessionInboxIdlePoll`（每 2s `SessionInboxLoad`，`SessionInboxIdleWake` 叫醒 park 的 select：`cmd/agent/cli_chat.go:5063/5106`）
  在下一个 round boundary 由 `chat_ops.go:777` 的 `loadSessionInbox → TakeJobsNotices` 取 1 封注入。
  日志实证 HP `gopi-163-poll-hp.log` 行 1444/1512/1517/1572：`chat alive -> notify only`。
- **dead**（没有活的 chat 进程）：起 `gopi chat --resume <session> --once --tools -p <邮件全文>` 让会话跑一轮处理这封邮件
  （即「notification 让它运行一次」），此时不走 notify（单通道，不双投）。
  日志实证行 1439 `wake chat dispatched async pid 1716331 alive True produced True bytes 1692303 -> 1692727`；
  行 1459 pid 1718698 produced True。
- searchbot 的 `/root/gopi-gmail-poll.py` 第 449-450 行注释同样有 live/dead 判断（有→notify 由 idle poller 唤醒；没有→
  `gopi chat --resume --once` 起一个）；其 dead 路改法是正文走 notify 注入 inbox、`-p` 只发不含正文触发句，效果同「只投一份」。
- 回信操作员 `<gopi-163-hp-b0c9c4b3c49a@163.com>`。
