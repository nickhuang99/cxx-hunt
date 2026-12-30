# 19-basic_syncbuf-emit — DIFF

**Feature**: std::basic_syncbuf::emit — P0053R7
**Why introduced**: P0053R7 规定 emit() 原子地把关联输出转给 wrapped，仅当自上次 emit 以来调用过 sync() 才调 wrapped->pubsync()；返回 false 时条件 (4.1)-(4.3)；成功后才清空关联输出（/3 Postconditions on success）。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_syncbuf/emit.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.syncbuf.members.html [syncstream.syncbuf.members]/1-4

## 穿透性用例
- case.cpp（DIFF）: FailBuf 写入失败后 emit() 返回 false（got 保持 hello）；再关掉 fail 写入 z 并 emit；pubsync 记录后 emit 触发 wrapped sync。min_emit_loses_buffer.cpp（最小复现）: sputn('abc') → emit 失败（wrapped xsputn 返回 0）→ 恢复后再次 emit：gcc/clang 仍能送出 [abc]，ftlc 得到 got=[] —— 失败时把缓冲清空了，违反 [syncstream.syncbuf.members]/3 'On success, the associated output is empty'（隐含失败时不得丢）与 P0053R7/LWG 3497 的 Postconditions 语义。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | false |
| min_emit_loses_buffer.cpp | 0/0 | 0/0 | 0/0 | false |

Stdout: case.cpp: gcc/clang 在 emit2 失败后保留未送出的 'XY'，后续成功 emit 得到 got=[hellozY]（Y=XY 中的 Y 与 z 的交错顺序）；ftlc 在失败时清空缓冲，got=[helloz]（X、Y 丢失）。min_emit: gcc/clang got=[abc]，ftlc got=[]

**Verdict: DIFF** — DIFF 根因：ftlc streambuf.hpp:56 emit() 无论成败都在末尾 __t.clear()（且失败时已送出的前缀也无法回滚），gcc/clang 仅在成功时清缓冲且失败时保留未送出的数据。新候选（非 #827/#828），见 issue-draft.md + dedup-search.txt。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
