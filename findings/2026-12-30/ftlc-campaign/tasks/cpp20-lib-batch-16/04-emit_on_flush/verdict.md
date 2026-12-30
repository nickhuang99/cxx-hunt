# 04-emit_on_flush — 支持

**Feature**: std::emit_on_flush / std::noemit_on_flush — P0053R7
**Why introduced**: P0053R7 规定 emit_on_flush/noemit_on_flush 操纵符：若 os.rdbuf() 是 basic_syncbuf<CharT,Traits,Allocator>* 则分别 set_emit_on_sync(true/false)，从而控制 flush 时是否真正 emit。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/emit_on_flush.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/ostream.manip.html [ostream.manip]/8,10

## 穿透性用例
- case.cpp: emit_on_flush 后 os<<std::flush 立即 emit 'a'；noemit_on_flush 后 flush 不 emit；再 emit_on_flush flush 送出 'b'；普通流无副作用。note_custom_alloc_manips.cpp（探针，不另立 feature）: 自定义 Allocator 的 basic_osyncstream 上操纵符全部失效 —— 与已知 OPEN #827 同根因（dynamic_cast 到 basic_syncbuf<C,Tr> 漏 Allocator 模板参数）。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: after_flush1=[a]|after_flush2=[a]|after_flush3=[ab]|end=[ab]|plain=[k] good=1|

**Verdict: 支持** — case.cpp 三方 md5 f38edd361205 一致；附带探针 note_custom_alloc_manips.cpp 复现 OPEN #827（known，不开新 issue）。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
