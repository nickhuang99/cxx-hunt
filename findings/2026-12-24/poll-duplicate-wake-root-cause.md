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
